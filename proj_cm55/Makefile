################################################################################
# \file Makefile
# \version 1.0
#
# \brief
# Makefile for configuring the Cortex-M55 core project
#
################################################################################
# \copyright
# (c) 2025-2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG.  SPDX-License-Identifier: Apache-2.0
# 
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
# 
#     http://www.apache.org/licenses/LICENSE-2.0
# 
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
################################################################################

include ../common.mk

################################################################################
# Basic Configuration
################################################################################


# Name of application (used to derive name of final linked file).
#
# If APPNAME is edited, ensure to update or regenerate launch
# configurations for your IDE.
APPNAME=proj_cm55

# If set to "true" or "1", display full command-lines when building.
VERBOSE=

# Choose which action to do (only one):
COMPONENTS+=MAIN              # Runs the audio benchmarking
#COMPONENTS+=TEST_ABF         # Test the beam forming algorithm
#COMPONENTS+=TEST_AEC         # Test the acoustic echo cancellation algorithm
#COMPONENTS+=TEST_ANR         # Test the noise suppression algorithm
#COMPONENTS+=TEST_KWS         # Test the keyword spotting algorithm
#COMPONENTS+=TEST_MFCC        # Test the feature extraction algorithm

################################################################################
# Advanced Configuration
################################################################################

# Enable optional code that is ordinarily disabled by default.
#
# Available components depend on the specific targeted hardware and firmware
# in use. In general, if you have
#
#    COMPONENTS=foo bar
#
# ... then code in directories named COMPONENT_foo and COMPONENT_bar will be
# added to the build
#
COMPONENTS+=CMSIS_DSP ML_TFLM ML_INT8x8 U55

ifeq (CPU, $(ENGINE_TYPE))
DEFINES+=USE_CPU_ENGINE
endif

# Like COMPONENTS, but disable optional code that was enabled by default.
DISABLE_COMPONENTS=

CORE=CM55
CORE_NAME=CM55_0

# By default the build system automatically looks in the Makefile's directory
# tree for source code and builds it. The SOURCES variable can be used to
# manually add source code to the build process from a location not searched
# by default, or otherwise not found by the build system.
SOURCES+=

# Like SOURCES, but for include directories. Value should be paths to
# directories (without a leading -I).
INCLUDES+=

INCLUDES+=$(SEARCH_cmsis)/COMPONENT_CMSIS_NN/Include
INCLUDES+=$(SEARCH_cmsis)/COMPONENT_CMSIS_DSP/Include

# Add additional defines to the build process (without a leading -D).
DEFINES+=CY_RETARGET_IO_CONVERT_LF_TO_CRLF

# Audio benchmarking defines
DEFINES+=FLOATING_POINT EXPORT="/**/" USE_CMSIS_DSP \
         OS_SUPPORT_CUSTOM \
         OVERRIDE_SPEEX_ALLOC \
         TF_LITE_STATIC_MEMORY=1 \
         ARM_MATH_LOOPUNROLL \
         ARM_FAST_ALLOW_TABLES ARM_FFT_ALLOW_TABLES \
         ARM_MATH_DSP 

ifeq (true, $(CM55_HELIUM))
DEFINES+=ARM_MATH_HELIUM \
         OVERRIDE_FB_COMPUTE_BANK32 OVERRIDE_FB_COMPUTE_PSD16 \
         OVERRIDE_ANR_VEC_MUL OVERRIDE_ANR_OLA OVERRIDE_ANR_POWER_SPECTRUM \
         OVERRIDE_ANR_HYPERGEOM_GAIN OVERRIDE_ANR_APOSTERIORI_SNR  \
         OVERRIDE_ANR_UPDATE_GAINS_LINEAR OVERRIDE_ANR_APPLY_SPEC_GAIN \
         OVERRIDE_ANR_UPDATE_NOISE_PROB OVERRIDE_ANR_UPDATE_ZETA \
         OVERRIDE_ANR_UPDATE_NOISE_ESTIMATE OVERRIDE_ANR_UPDATE_GAINS_CRITICAL_BANDS \
         OVERRIDE_ANR_COMPUTE_GAIN_FLOOR \
         OVERRIDE_MDF_DC_NOTCH OVERRIDE_MDF_INNER_PROD \
         OVERRIDE_MDF_POWER_SPECTRUM OVERRIDE_MDF_POWER_SPECTRUM_ACCUM \
         OVERRIDE_MDF_SPECTRAL_MUL_ACCUM OVERRIDE_MDF_SPECTRAL_MUL_ACCUM16 \
         OVERRIDE_MDF_VEC_SUB16 OVERRIDE_MDF_VEC_SUB \
         OVERRIDE_MDF_VEC_SCALE OVERRIDE_MDF_ADJUST_PROP OVERRIDE_MDF_SMOOTHED_ADD \
         OVERRIDE_MDF_WEIGHT_SPECT_MUL_CONJ OVERRIDE_MDF_PREEMPH_FLT OVERRIDE_MDF_STRIDED_PREEMPH_FLT \
         OVERRIDE_MDF_DEEMPH OVERRIDE_MDF_SMOOTH_FE_NRG OVERRIDE_MDF_FILTERED_SPEC_AD_XCORR \
         OVERRIDE_MDF_CONVERG_LEARN_RATE_CALC OVERRIDE_MDF_NORM_LEARN_RATE_CALC 
endif

# TFLM related defines
ifeq (NPU, $(ENGINE_TYPE))
DEFINES+=CY_ML_MODEL_MEM=.cy_socmem_data MTB_ML_ETHOSU_CACHE_MGMT_TYPE=MTB_ML_ETHOSU_CACHE_MGMT_OUTER_LAYERS
else
DEFINES+=
endif
# Select softfp or hardfp floating point. Default is softfp.
VFP_SELECT+=hardfp

ifeq (cm55, $(BENCHMARK_CPU))
# Include Audio benchmarking files
include ../audiomark.mk
DEFINES+=BENCHMARK_CPU_CM55
else
CY_IGNORE+=$(SEARCH_audiomark)/main
CY_IGNORE+=$(SEARCH_audiomark)
CY_IGNORE+=$(SEARCH_audiomark)/main/ports
CY_IGNORE+=$(SEARCH_audiomark)/ports
CY_IGNORE+=$(SEARCH_audiomark)/main/lib/speexdsp/doc
CY_IGNORE+=$(SEARCH_audiomark)/lib/speexdsp/doc
CY_IGNORE+=$(SEARCH_audiomark)/main/lib/speexdsp/libspeexdsp/sampleenc.c
CY_IGNORE+=$(SEARCH_audiomark)/lib/speexdsp/libspeexdsp/sampleenc.c
CY_IGNORE+=$(SEARCH_audiomark)/main/lib/speexdsp/libspeexdsp/sampledec.c
CY_IGNORE+=$(SEARCH_audiomark)/lib/speexdsp/libspeexdsp/sampledec.c
CY_IGNORE+=$(SEARCH_audiomark)/main/lib/speexdsp/libspeexdsp/filterbank_opt_helium.c
CY_IGNORE+=$(SEARCH_audiomark)/lib/speexdsp/libspeexdsp/filterbank_opt_helium.c
endif

ifeq (dtcm, $(CM55_HEAP))
DEFINES+=HEAP_ON_DTCM
endif

# Additional / custom C compiler flags.
#
# NOTE: Includes and defines should use the INCLUDES and DEFINES variable
# above.
ifeq (LLVM_ARM, $(TOOLCHAIN))
CFLAGS+=-O3 -ffast-math -ffunction-sections -fdata-sections \
        -mfloat-abi=hard -gdwarf-4 -std=gnu11
else ifeq (ARM, $(TOOLCHAIN))
CFLAGS+=-Ofast -ffast-math -ffunction-sections -fdata-sections \
        -mfloat-abi=hard -gdwarf-4 -std=gnu11
endif

ifeq (true, $(CM55_HELIUM))
CFLAGS+=-mcpu=cortex-m55
else
CFLAGS+=-mcpu=cortex-m55+nomve
endif

# Additional / custom C++ compiler flags.
#
# NOTE: Includes and defines should use the INCLUDES and DEFINES variable
# above.
ifeq (LLVM_ARM, $(TOOLCHAIN))
CXXFLAGS+=-O3 -ffast-math -ffunction-sections -fdata-sections \
          -mfloat-abi=hard
else ifeq (ARM, $(TOOLCHAIN))
CXXFLAGS+=-Ofast -ffast-math -ffunction-sections -fdata-sections \
          -mfloat-abi=hard
endif

ifeq (true, $(CM55_HELIUM))
CXXFLAGS+=-mcpu=cortex-m55
else
CXXFLAGS+=-mcpu=cortex-m55+nomve
endif

# Additional / custom assembler flags.
#
# NOTE: Includes and defines should use the INCLUDES and DEFINES variable
# above.
ASFLAGS+=

# Additional / custom linker flags.
LDFLAGS+=

# Additional / custom libraries to link in to the application.
LDLIBS+=

# Path to the linker script to use (if empty, use the default linker script).
ifeq (NPU, $(ENGINE_TYPE))
   ifeq (dtcm, $(CM55_HEAP))
       LINKER_SCRIPT=$(wildcard ../bsps/TARGET_$(TARGET)/COMPONENT_CM55/TOOLCHAIN_$(TOOLCHAIN)/linker_u55_heap_dtcm.*)
   else
       LINKER_SCRIPT=$(wildcard ../bsps/TARGET_$(TARGET)/COMPONENT_CM55/TOOLCHAIN_$(TOOLCHAIN)/linker_u55_heap_socmem.*)
   endif
else
   ifeq (dtcm, $(CM55_HEAP))
       LINKER_SCRIPT=$(wildcard ../bsps/TARGET_$(TARGET)/COMPONENT_CM55/TOOLCHAIN_$(TOOLCHAIN)/linker_cpu_heap_dtcm.*)
   else
       LINKER_SCRIPT=$(wildcard ../bsps/TARGET_$(TARGET)/COMPONENT_CM55/TOOLCHAIN_$(TOOLCHAIN)/linker_cpu_heap_socmem.*)
   endif
endif

# Custom pre-build commands to run.
PREBUILD=

# Custom post-build commands to run.
POSTBUILD=


################################################################################
# Paths
################################################################################

# Relative path to the project directory (default is the Makefile's directory).
#
# This controls where automatic source code discovery looks for code.
CY_APP_PATH=

# Relative path to the shared repo location.
#
# All .mtb files have the format, <URI>#<COMMIT>#<LOCATION>. If the <LOCATION> 
# field begins with $$ASSET_REPO$$, then the repo is deposited in the path 
# specified by the CY_GETLIBS_SHARED_PATH variable. The default location is one 
# directory level above the current app directory. This is used with 
# CY_GETLIBS_SHARED_NAME variable, which specifies the directory name.
CY_GETLIBS_SHARED_PATH=../..

# Directory name of the shared repo location.
#
CY_GETLIBS_SHARED_NAME=mtb_shared

# Absolute path to the compiler's "bin" directory.
#
# The default depends on the selected TOOLCHAIN (GCC_ARM uses the ModusToolbox
# software provided compiler by default).
CY_COMPILER_PATH?=

include $(CY_TOOLS_DIR)/make/start.mk
