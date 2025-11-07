[Click here](../README.md) to view the README.

## Design and implementation

The design of this application allows you to run the audio benchmarking on the CM33 or CM55 CPU, which can be configured by setting the `BENCHMARK_CPU` value in the *[common.mk](../common.mk)* file. By default, this code example runs the audio benchmarking on CM55 CPU. You can also choose to use an NPU while inferencing the machine learning model by setting the `ENGINE_TYPE` value in the *[common.mk](../common.mk)* file. If the audio benchmarking runs on CM55, it uses the Ethos-U55 as NPU. If the audio benchmarking runs on CM33, it uses the NNLITE as NPU.

Another option available when running audio benchmarking on CM55 only is the placement of the heap. You can choose to place the CM55 HEAP on `DTCM` or `SOCMEM` by setting the `CM55_HEAP` value in the *[common.mk](../common.mk)* file. By default, the HEAP is placed on `DTCM`. One more option available for running the audio benchmarking on CM55 is the usage of Arm&reg; Helium instructions, which can enhance compute performance. By default, it is enabled. To disable this option, set the `CM55_HELIUM` value in the *[common.mk](../common.mk)* file.

The firmware is designed to run for the best performance. The following table shows the optimizations made for each core:

CM33 performance optimizations | CM55 performance optimizations
-------------------|--------------------
Place critical code on `.cy_sram_code` | Place critical code on `.cy_itcm`
Place read data only on SRAM | Place read data only on DTCM or ITCM
Use NNLITE NPU | Use Ethos-U55 NPU
Place model weights in SRAM0 bank | Place weights in the SOCMEM <br> Place HEAP on DTCM

<br>

The firmware applies some power optimizations to achieve the lowest power numbers while obtaining the best audio benchmarking score for a given configuration. The following table lists the optimizations for each project.

CM33 power optimizations | CM55 power optimizations
-------------------------|--------------------------
Disable unused SRAM macros (64 KB each) | Disable unused SOCMEM partitions (512 KB each) <br> Change the low power domain clock (HFCLK0) to run from IHO (50 MHz) <br> Set the HFCLK0 divider to 16

<br>