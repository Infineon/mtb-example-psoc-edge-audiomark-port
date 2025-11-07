/**
 * Copyright (C) 2022 EEMBC
 * Copyright (C) 2022 Arm Limited
 * Copyright (C) 2025 Infineon Technologies AG
 *
 * All EEMBC Benchmark Software are products of EEMBC and are provided under the
 * terms of the EEMBC Benchmark License Agreements. The EEMBC Benchmark Software
 * are proprietary intellectual properties of EEMBC and its Members and is
 * protected under all applicable laws, including all applicable copyright laws.
 *
 * If you received this EEMBC Benchmark Software without having a currently
 * effective EEMBC Benchmark License Agreement, you must discontinue use.
 *
 * Modifications by Infineon Technologies AG:
 *
 * This version of the code has been modified to run on the PSOC Edge platform.
 */

#include "ee_audiomark.h"
#include "ee_api.h"

#include "dsp/none.h"

#include "ee_nn.h"

#include "cybsp.h"

// These are the input audio files and some scratchpad
#ifdef COMPONENT_U55
__attribute__((section(".cy_socmem_data")))
int16_t downlink_audio[NINPUT_SAMPLES] = {
#else
const int16_t downlink_audio[NINPUT_SAMPLES] = {
#endif
#include "ee_data/noise.txt"
};
#ifdef USE_CPU_ENGINE
__attribute__((section(".cy_socmem_data")))
int16_t left_microphone_capture[NINPUT_SAMPLES] = {
#else
const int16_t left_microphone_capture[NINPUT_SAMPLES] = {
#endif
#include "ee_data/left0.txt"
};
#ifdef USE_CPU_ENGINE
__attribute__((section(".cy_socmem_data")))
int16_t right_microphone_capture[NINPUT_SAMPLES] = {
#else
const int16_t right_microphone_capture[NINPUT_SAMPLES] = {
#endif
#include "ee_data/right0.txt"
};
#ifdef USE_CPU_ENGINE
    #ifdef HEAP_ON_DTCM
    __attribute__((section(".cy_socmem_data")))
    #endif
#endif
int16_t for_asr[NINPUT_SAMPLES];


#include "mtb_ml.h"

#ifdef COMPONENT_ML_TFLM_LESS
    #include "DS_CNN_KWS_tflm_less_model_int8x8.h"
#else
    #include "DS_CNN_KWS_tflm_model_int8x8.h" 
#endif

/* KWS Model Data */
mtb_ml_model_bin_t kws_model_bin = {
    MTB_ML_MODEL_BIN_DATA(DS_CNN_KWS)
};
/* NN Model Object */
mtb_ml_model_t *kws_model_obj;
/* Output/result buffers for the inference engine */
int8_t *kws_result_buffer;

#ifdef COMPONENT_U55
uint8_t kws_tensor_arena[DS_CNN_KWS_ARENA_SIZE] __attribute__((aligned(16)))
                                                __attribute__((section(".cy_socmem_data")));
#elif defined(COMPONENT_ML_TFLM)
    #ifdef HEAP_ON_DTCM
    uint8_t kws_tensor_arena[DS_CNN_KWS_ARENA_SIZE] __attribute__((aligned(16)))
                                                    __attribute__((section(".cy_socmem_data")));
    #else
    uint8_t kws_tensor_arena[DS_CNN_KWS_ARENA_SIZE] __attribute__((aligned(16)));
    #endif
#endif

#ifndef COMPONENT_ML_TFLM_LESS
mtb_ml_model_buffer_t kws_model_buffer =
{
    .tensor_arena = kws_tensor_arena,
    .tensor_arena_size = DS_CNN_KWS_ARENA_SIZE
};
#endif

#define KWS_MODEL_OUTPUT_SIZE  12

// These are the inter-component buffers
int16_t audio_input[SAMPLES_PER_AUDIO_FRAME];       // 1
int16_t left_capture[SAMPLES_PER_AUDIO_FRAME];      // 2
int16_t right_capture[SAMPLES_PER_AUDIO_FRAME];     // 3
int16_t beamformer_output[SAMPLES_PER_AUDIO_FRAME]; // 4
int16_t aec_output[SAMPLES_PER_AUDIO_FRAME];        // 5
int16_t audio_fifo[AUDIO_FIFO_SAMPLES];             // 6
int8_t  mfcc_fifo[MFCC_FIFO_BYTES];                 // 7
int8_t  classes[OUT_DIM];                           // 8

void *
th_malloc(size_t size, int req)
{
    switch (req)
    {
        // The system integrator can assign working memory wherever they like
        case COMPONENT_BMF:
        case COMPONENT_AEC:
        case COMPONENT_ANR:
        case COMPONENT_KWS:
        default:
            return malloc(size);
    }
}

void
th_free(void *mem, int req)
{
    switch (req)
    {
        // The system integrator can assign working memory wherever they like
        case COMPONENT_BMF:
        case COMPONENT_AEC:
        case COMPONENT_ANR:
        case COMPONENT_KWS:
        default:
            free(mem);
    }
}

void *
th_memcpy(void *restrict dst, const void *restrict src, size_t n)
{
    return memcpy(dst, src, n);
}

void *
th_memmove(void *restrict dst, const void *restrict src, size_t n)
{
    return memmove(dst, src, n);
}

void *
th_memset(void *b, int c, size_t len)
{
    return memset(b, c, len);
}

ee_status_t
th_cfft_init_f32(ee_cfft_f32_t *p_instance, int fft_length)
{
    arm_status status;

    if (fft_length != 128)
    {
        return EE_STATUS_ERROR;
    }
    //status = arm_cfft_init_f32(p_instance, fft_length);
    status = arm_cfft_init_128_f32(p_instance);
    if (!status)
    {
        return EE_STATUS_ERROR;
    }
    return EE_STATUS_OK;
}

void
th_cfft_f32(ee_cfft_f32_t *p_instance,
            ee_f32_t      *p_buf,
            uint8_t        ifftFlag,
            uint8_t        bitReverseFlagR)
{
    arm_cfft_f32(p_instance, p_buf, ifftFlag, bitReverseFlagR);
}

ee_status_t
th_rfft_init_f32(ee_rfft_f32_t *p_instance, int fft_length)
{
    arm_status status;
/*
    status = arm_rfft_fast_init_f32(p_instance, fft_length);

    if (!status)
    {
        return EE_STATUS_ERROR;
    }
*/
    if (fft_length == 128)
    {
        status = arm_rfft_fast_init_128_f32(p_instance);

        if (!status)
        {
            return EE_STATUS_ERROR;
        }
    }
    else if (fft_length == 1024)
    {
        status = arm_rfft_fast_init_1024_f32(p_instance);

        if (!status)
        {
            return EE_STATUS_ERROR;
        }
    }
    else
    {
        return EE_STATUS_ERROR;
    }    

    return EE_STATUS_OK;
}

void
th_rfft_f32(ee_rfft_f32_t *p_instance,
            ee_f32_t      *p_in,
            ee_f32_t      *p_out,
            uint8_t        ifftFlag)
{
    arm_rfft_fast_f32(p_instance, p_in, p_out, ifftFlag);
}

void
th_absmax_f32(const ee_f32_t *p_in,
              uint32_t        len,
              ee_f32_t       *p_max,
              uint32_t       *p_index)
{
    arm_absmax_f32(p_in, len, p_max, p_index);
}

void
th_cmplx_mult_cmplx_f32(const ee_f32_t *p_a,
                        const ee_f32_t *p_b,
                        ee_f32_t       *p_c,
                        uint32_t        len)
{
    arm_cmplx_mult_cmplx_f32(p_a, p_b, p_c, len);
}

void
th_cmplx_conj_f32(const ee_f32_t *p_a, ee_f32_t *p_c, uint32_t len)
{
    arm_cmplx_conj_f32(p_a, p_c, len);
}

void
th_cmplx_dot_prod_f32(const ee_f32_t *p_a,
                      const ee_f32_t *p_b,
                      uint32_t        len,
                      ee_f32_t       *p_r,
                      ee_f32_t       *p_i)
{
    arm_cmplx_dot_prod_f32(p_a, p_b, len, p_r, p_i);
}

void
th_int16_to_f32(const int16_t *p_src, ee_f32_t *p_dst, uint32_t len)
{
    arm_q15_to_float(p_src, p_dst, len);
}

void
th_f32_to_int16(const ee_f32_t *p_src, int16_t *p_dst, uint32_t len)
{
    arm_float_to_q15(p_src, p_dst, len);
}
void
th_add_f32(ee_f32_t *p_a, ee_f32_t *p_b, ee_f32_t *p_c, uint32_t len)
{
    arm_add_f32(p_a, p_b, p_c, len);
}

void
th_subtract_f32(ee_f32_t *p_a, ee_f32_t *p_b, ee_f32_t *p_c, uint32_t len)
{
    arm_sub_f32(p_a, p_b, p_c, len);
}

void
th_dot_prod_f32(ee_f32_t *p_a, ee_f32_t *p_b, uint32_t len, ee_f32_t *p_result)
{
    arm_dot_prod_f32(p_a, p_b, len, p_result);
}

void
th_multiply_f32(ee_f32_t *p_a, ee_f32_t *p_b, ee_f32_t *p_c, uint32_t len)
{
    arm_mult_f32(p_a, p_b, p_c, len);
}

void
th_cmplx_mag_f32(ee_f32_t *p_a, ee_f32_t *p_c, uint32_t len)
{
    arm_cmplx_mag_f32(p_a, p_c, len);
}

void
th_offset_f32(ee_f32_t *p_a, ee_f32_t offset, ee_f32_t *p_c, uint32_t len)
{
    arm_offset_f32(p_a, offset, p_c, len);
}

void
th_vlog_f32(ee_f32_t *p_a, ee_f32_t *p_c, uint32_t len)
{
    arm_vlog_f32(p_a, p_c, len);
}

void
th_mat_vec_mult_f32(ee_matrix_f32_t *p_a, ee_f32_t *p_b, ee_f32_t *p_c)
{
    arm_matrix_instance_f32 m;
    m.numCols = p_a->numCols;
    m.numRows = p_a->numRows;
    m.pData   = p_a->pData;
    arm_mat_vec_mult_f32(&m, p_b, p_c);
}

typedef int8_t input_tensor_t[490];
typedef int8_t output_tensor_t[12];


#if defined(TF_INTERPRETER)
    #if defined(ETHOSU_ARCH)
        int extern ethosu_nn_init(void);
        extern int classify_on_ethosu(const input_tensor_t in_data, output_tensor_t out_data);
    #else
        int extern cmsis_nn_init(void);
        extern int classify_on_cmsis_nn(const input_tensor_t in_data, output_tensor_t out_data);
    #endif
#endif
void
th_nn_init(void) {


#if defined(TF_INTERPRETER)
    #if defined(ETHOSU_ARCH)
        ethosu_nn_init();
    #else
        cmsis_nn_init();
    #endif
#else
    cy_rslt_t result;
    int output_size;

    mtb_ml_init(3 /* Priority */);

    /* Initialize the neural network */
    result = mtb_ml_model_init(&kws_model_bin,
    #ifdef COMPONENT_ML_TFLM_LESS
                               NULL,
    #else
                               &kws_model_buffer,
    #endif
                               &kws_model_obj);

    if (CY_RSLT_SUCCESS != result)
    {
        printf("MTB ML initialization failure: %lu\r\n", (unsigned long) result);
        CY_ASSERT(0);
    }

    mtb_ml_model_get_output(kws_model_obj, &kws_result_buffer, &output_size);
#endif


}

ee_status_t
th_nn_classify(const input_tensor_t in_data, output_tensor_t out_data) {

    ee_status_t status;

    status = mtb_ml_model_run(kws_model_obj, (int8_t *) in_data);
    memcpy(out_data, kws_result_buffer, KWS_MODEL_OUTPUT_SIZE);

    return status;
}