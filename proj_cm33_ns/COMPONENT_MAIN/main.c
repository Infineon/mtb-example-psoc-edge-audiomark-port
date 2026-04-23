/*****************************************************************************
* File Name        : main.c
*
* Description      : This source file contains the main routine for CM33 in 
*                    the audio benchmarking project.
*
* Related Document : See README.md
*
*******************************************************************************
* (c) 2025-2026, Infineon Technologies AG, or an affiliate of Infineon
* Technologies AG. All rights reserved.
* This software, associated documentation and materials ("Software") is
* owned by Infineon Technologies AG or one of its affiliates ("Infineon")
* and is protected by and subject to worldwide patent protection, worldwide
* copyright laws, and international treaty provisions. Therefore, you may use
* this Software only as provided in the license agreement accompanying the
* software package from which you obtained this Software. If no license
* agreement applies, then any use, reproduction, modification, translation, or
* compilation of this Software is prohibited without the express written
* permission of Infineon.
*
* Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
* IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
* INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
* THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
* SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
* Infineon reserves the right to make changes to the Software without notice.
* You are responsible for properly designing, programming, and testing the
* functionality and safety of your intended application of the Software, as
* well as complying with any legal requirements related to its use. Infineon
* does not guarantee that the Software will be free from intrusion, data theft
* or loss, or other breaches ("Security Breaches"), and Infineon shall have
* no liability arising out of any Security Breaches. Unless otherwise
* explicitly approved by Infineon, the Software may not be used in any
* application where a failure of the Product or any consequences of the use
* thereof can reasonably be expected to result in personal injury.
*******************************************************************************/
#include "cybsp.h"

#ifdef BENCHMARK_CPU_CM33
#include "retarget_io_init.h"
#include "ee_audiomark.h"

/*****************************************************************************
* Macros
*****************************************************************************/
#define SYSTICK_MAX_CNT 0xFFFFFF

/*****************************************************************************
* Global Variables
*****************************************************************************/
uint32_t systick_ov = 0;

/* For the RetargetIO (Debug UART) usage */
cy_stc_scb_uart_context_t  CYBSP_DEBUG_UART_context;  /** UART context */
mtb_hal_uart_t             cy_retarget_io_uart_obj;  /** UART HAL object */

/*****************************************************************************
* Function Prototypes
*****************************************************************************/
bool time_audio_benchmark_run(uint32_t iterations, uint32_t *dt);
void systick_callback(void);
uint32_t th_microseconds(void);

/*****************************************************************************
* Function Definitions
*****************************************************************************/

/*****************************************************************************
* Function Name: time_audio_benchmark_run
******************************************************************************
* Summary:
* Execute the audio benchmarking run function for a specified number of 
* iterations.
*
* Parameters:
*  iterations - Number of iterations to run the audio benchmarking
*  dt - Pointer to store the elapsed time in microseconds
*
* Return:
*  bool - true if an error occurred, false otherwise
*
*****************************************************************************/
bool time_audio_benchmark_run(uint32_t iterations, uint32_t *dt)
{
    uint32_t t0  = 0;
    uint32_t t1  = 0;
    bool     err = false;

    /* Set the UART pins to High-Z */
    Cy_GPIO_SetDrivemode(CYBSP_DEBUG_UART_RX_PORT, CYBSP_DEBUG_UART_RX_PIN, CY_GPIO_DM_ANALOG);
    Cy_GPIO_SetDrivemode(CYBSP_DEBUG_UART_TX_PORT, CYBSP_DEBUG_UART_TX_PIN, CY_GPIO_DM_ANALOG);   

    t0 = th_microseconds();
    for (uint32_t i = 0; i < iterations; ++i)
    {
        if (ee_audiomark_run())
        {
            err = true;
            break;
        }
    }
    t1  = th_microseconds();
    *dt = t1 - t0;

    /* Set the UART pins to the orignal configuration */
    Cy_GPIO_Pin_Init(CYBSP_DEBUG_UART_RX_PORT, CYBSP_DEBUG_UART_RX_PIN, &CYBSP_DEBUG_UART_RX_config);
    Cy_GPIO_Pin_Init(CYBSP_DEBUG_UART_TX_PORT, CYBSP_DEBUG_UART_TX_PIN, &CYBSP_DEBUG_UART_TX_config);    

    return err;
}

/*****************************************************************************
* Function Name: systick_callback
******************************************************************************
* Summary:
* Number of times the system tick has overflowed.
*
* Parameters:
*  void
*
* Return:
*  void
*
*****************************************************************************/
void systick_callback(void) 
{
    systick_ov++;
}

/*****************************************************************************
* Function Name: th_microseconds
******************************************************************************
* Summary:
* Returns the current number of ticks.
*
* Parameters:
*  void
*
* Return:
*  uint32_t number of ticks
*
*****************************************************************************/
uint32_t th_microseconds(void) 
{
    uint32_t intr;
    uint32_t ticks;

    intr = Cy_SysLib_EnterCriticalSection();
    ticks = ((SYSTICK_MAX_CNT - Cy_SysTick_GetValue()) + (systick_ov * (SYSTICK_MAX_CNT+1)));
    Cy_SysLib_ExitCriticalSection(intr);
    return ticks;   
}

#endif

/*****************************************************************************
* Macros
*****************************************************************************/
/* The timeout value in microsecond used to wait for core to be booted */
#define CM55_BOOT_WAIT_TIME_USEC            (10U)
#define WAIT_PRINTF_TO_COMPLETE 50u

/*****************************************************************************
* Variables
*****************************************************************************/

/*****************************************************************************
* Function Definitions
*****************************************************************************/

/*****************************************************************************
* Function Name: main
******************************************************************************
* Summary:
* This is the main function of the CM33 non-secure application.
*
* It initializes the device and board peripherals. It disables the unused
* SRAM memory.
* If audio benchmarking runs in this core, it prepares to get to the lowest 
* power number by reducing PLL frequency and executes the audio benchmarking
* flow. Otherwise, goes to deep-sleep mode.
*
* Parameters:
*  void
*
* Return:
*  int
*
*****************************************************************************/
int main(void)
{
    cy_rslt_t result;
#ifdef BENCHMARK_CPU_CM33
    bool     err        = false;
    uint32_t iterations = 1;
    uint32_t dt         = 0;
#endif

#if defined (CY_DEVICE_SECURE)
    cyhal_wdt_t wdt_obj;

    /* Clear watchdog timer so that it doesn't trigger a reset */
    result = cyhal_wdt_init(&wdt_obj, cyhal_wdt_get_max_timeout_ms());
    CY_ASSERT(CY_RSLT_SUCCESS == result);
    cyhal_wdt_free(&wdt_obj);
#endif

    /* Initialize the device and board peripherals */
    result = cybsp_init();

    /* Board init failed. Stop program execution */
    if (CY_RSLT_SUCCESS != result)
    {
        /* Disable all interrupts. */
        __disable_irq();

        CY_ASSERT(0);

        /* Infinite loop */
        while(true);
    }

    /* Enable global interrupts */
    __enable_irq();

    /* Place the RRAM in sleep mode */
    Cy_RRAM_EnableSleepMode(RRAMC0);

    /* Enable CM55. */
    /* CY_CM55_APP_BOOT_ADDR must be updated if CM55 memory layout is changed.*/
    Cy_SysEnableCM55(MXCM55, CY_CM55_APP_BOOT_ADDR, CM55_BOOT_WAIT_TIME_USEC);

    /* Disable unused SRAM MACROs */
    /* Disable parts of SRAM0 (which MACROs depend on CoreMark running in this core)*/
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM0_MEMORY, CY_SYSPM_SRAM0_MACRO_1, CY_SYSPM_SRAM_PWR_MODE_OFF);
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM0_MEMORY, CY_SYSPM_SRAM0_MACRO_2, CY_SYSPM_SRAM_PWR_MODE_OFF);
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM0_MEMORY, CY_SYSPM_SRAM0_MACRO_3, CY_SYSPM_SRAM_PWR_MODE_OFF);
#ifndef BENCHMARK_CPU_CM33
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM0_MEMORY, CY_SYSPM_SRAM0_MACRO_4, CY_SYSPM_SRAM_PWR_MODE_OFF);
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM0_MEMORY, CY_SYSPM_SRAM0_MACRO_6, CY_SYSPM_SRAM_PWR_MODE_OFF);
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM0_MEMORY, CY_SYSPM_SRAM0_MACRO_7, CY_SYSPM_SRAM_PWR_MODE_OFF);

    /* Disable parts of SRAM1 (which MACROs depend on CoreMark running in this core) */
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM1_MEMORY, CY_SYSPM_SRAM0_MACRO_1, CY_SYSPM_SRAM_PWR_MODE_OFF);
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM1_MEMORY, CY_SYSPM_SRAM0_MACRO_2, CY_SYSPM_SRAM_PWR_MODE_OFF);
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM1_MEMORY, CY_SYSPM_SRAM0_MACRO_4, CY_SYSPM_SRAM_PWR_MODE_OFF);
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM1_MEMORY, CY_SYSPM_SRAM0_MACRO_5, CY_SYSPM_SRAM_PWR_MODE_OFF);
    Cy_SysPm_SetSRAMMacroPwrMode(CY_SYSPM_SRAM1_MEMORY, CY_SYSPM_SRAM0_MACRO_6, CY_SYSPM_SRAM_PWR_MODE_OFF);
#endif /* BENCHMARK_CPU_CM33 */

#ifdef BENCHMARK_CPU_CM33

    static cy_stc_dpll_lp_config_t dpll_200MHz_config =
    {
        .feedbackDiv = 28,
        .referenceDiv = 7,
        .outputDiv = 1,
        .pllDcoMode = false,
        .outputMode = CY_SYSCLK_FLLPLL_OUTPUT_AUTO,
        .fracDiv = 0,
        .fracDitherEn = false,
        .fracEn = true,
        .dcoCode = 0xFU,
        .kiInt = 0xAU,
        .kiFrac = 0xBU,
        .kiSscg = 0x7U,
        .kpInt = 0x8U,
        .kpFrac = 0x9U,
        .kpSscg = 0x7U,
    };
    static cy_stc_pll_manual_config_t pll_200MHz_config =
    {
        .lpPllCfg = &dpll_200MHz_config,
    };

    /* Reduce the PLL clock to 200 MHz */
    Cy_SysClk_DpllLpDisable(0);   
    Cy_SysClk_DpllLpManualConfigure(0, &pll_200MHz_config);
    Cy_SysClk_DpllLpEnable(0, 10000u);
    Cy_SysClk_ClkHfSetDivider(0,CY_SYSCLK_CLKHF_NO_DIVIDE);

    /* Initialize retarget-io to use the debug UART port */
    init_retarget_io();

    /* \x1b[2J\x1b[;H - ANSI ESC sequence for clear screen */
    printf("\x1b[2J\x1b[;H");

    /* Initialize the System Tick */
    Cy_SysTick_Init(CY_SYSTICK_CLOCK_SOURCE_CLK_TIMER, 0xFFFFFF);
    Cy_SysTick_SetCallback(0, systick_callback);

    /* Enable global interrupts */
    __enable_irq();

    if (ee_audiomark_initialize())
    {
        printf("Failed to initialize\n");
        return -1;
    }

    printf("Computing run speed\n");

    /* Wait to print message */
    Cy_SysLib_Delay(WAIT_PRINTF_TO_COMPLETE);

    do
    {
        iterations *= 2;
        err = time_audio_benchmark_run(iterations, &dt);
        if (err)
        {
            break;
        }
    } while (dt < 1e6);

    if (err == true)
    {
        printf("Error computing\n\r");
    }

/* Must run for 10 sec. or at least 10 iterations */
    float scale = 11e6 / dt;
    iterations  = (uint32_t)((float)iterations * scale);
    iterations  = iterations < 10 ? 10 : iterations;

    printf("Measuring\n");

    /* Wait to print message */
    Cy_SysLib_Delay(WAIT_PRINTF_TO_COMPLETE);

    err = time_audio_benchmark_run(iterations, &dt);
    if (err)
    {
        printf("Failed main performance run\n");
        goto exit;
    }

    /**
     * The input stream is 24e3 samples at 16 kHz, which means to exactly
     * match the throughput of the stream the score would be one iteration
     * per 1.5 seconds. The score is how many times faster than the ADC
     * the pipeline runs. x 1000 to make it a bigger number.
     */
    float sec   = (float)dt / 1.0e6f;
    float score = (float)iterations / sec * 1000.f * (1 / 1.5f);
    float score_mhz = (float) (score / (SystemCoreClock/1000000));

    printf("Total runtime    : %.3f seconds\n", sec);
    printf("Total iterations : %d iterations\n", iterations);
    printf("Score            : %f Marks\n", score);
    printf("Score per MHz    : %f Marks per MHz\n", score_mhz);

    exit:
    ee_audiomark_release();

#endif /* BENCHMARK_CPU_CM33 */

    for (;;)
    {
        Cy_SysPm_CpuEnterDeepSleep(CY_SYSPM_WAIT_FOR_INTERRUPT);
    }  

    return 0;
}

/* [] END OF FILE */
