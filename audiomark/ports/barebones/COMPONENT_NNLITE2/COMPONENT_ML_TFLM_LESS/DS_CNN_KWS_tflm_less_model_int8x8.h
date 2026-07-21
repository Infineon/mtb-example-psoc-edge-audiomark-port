// This file is generated. Do not edit.
// Generated on: 14.07.2026 11:35:26
// Build version: 3.4.0.16924

#ifndef DS_CNN_KWS_GEN_H
#define DS_CNN_KWS_GEN_H

#include "tensorflow/lite/c/common.h"

#ifdef __cplusplus
extern "C" {
#endif  // __cplusplus

#define DS_CNN_KWS_MODEL_CONST_DATA_SIZE 36624
#define DS_CNN_KWS_MODEL_INIT_DATA_SIZE 3496
#define DS_CNN_KWS_MODEL_UNINIT_DATA_SIZE 17628

#define DS_CNN_KWS_MODEL_ARENA_SIZE 16000

// Sets up the model with init and prepare steps.
TfLiteStatus DS_CNN_KWS_init();
// Returns the input tensor with the given index.
TfLiteTensor *DS_CNN_KWS_input(int index);
// Returns the output tensor with the given index.
TfLiteTensor *DS_CNN_KWS_output(int index);
// Runs inference for the model.
TfLiteStatus DS_CNN_KWS_invoke();
// Resets all variable tensors
TfLiteStatus DS_CNN_KWS_reset();

// Returns the number of input tensors.
size_t DS_CNN_KWS_inputs();

// Returns the number of output tensors.
size_t DS_CNN_KWS_outputs();

// Return the buffer pointer of input tensor
void *DS_CNN_KWS_input_ptr(int index);

// Return the buffer size of input tensor
size_t DS_CNN_KWS_input_size(int index);

// Return the dimention size of input tensor
int DS_CNN_KWS_input_dims_len(int index);

// Return the dimention buffer pointer of input tensor
int *DS_CNN_KWS_input_dims(int index);

// Return the buffer pointer of output tensor
void *DS_CNN_KWS_output_ptr(int index);

// Return the buffer size of output tensor
size_t DS_CNN_KWS_output_size(int index);

// Return the dimention size of output tensor
int DS_CNN_KWS_output_dims_len(int index);

// Return the dimention buffer pointer of output tensor
int *DS_CNN_KWS_output_dims(int index);

#ifdef __cplusplus
}  // extern "C"
#endif  // __cplusplus

#endif
