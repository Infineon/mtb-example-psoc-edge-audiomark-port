################################################################################
# \file Makefile
# \version 1.0
#
# \brief
# Makefile for configuring the Cortex-M33 core project
#
################################################################################
# \copyright
# (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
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
APPNAME=proj_cm33_ns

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
COMPONENTS+=CMSIS_DSP ML_TFLM_LESS ML_INT8x8

ifeq (NPU, $(ENGINE_TYPE))
COMPONENTS+=NNLITE2
else
COMPONENTS+=ML_CM33_ONLY
endif

# Like COMPONENTS, but disable optional code that was enabled by default.
DISABLE_COMPONENTS=

CORE=CM33
CORE_NAME=CM33_0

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
		 ARM_MATH_DSP \
		 OS_SUPPORT_CUSTOM \
		 OVERRIDE_SPEEX_ALLOC \
		 TF_LITE_STATIC_MEMORY=1 \
         ARM_MATH_LOOPUNROLL \
		 ARM_FAST_ALLOW_TABLES ARM_FFT_ALLOW_TABLES \
         ARM_MATH_LOOPUNROLL \

# TFLM related defines
DEFINES+=CY_ML_MODEL_MEM=.cy_sram_code
DEFINES+=TF_LITE_STATIC_MEMORY TF_LITE_MICRO_USE_OFFLINE_OP_USER_DATA TF_LITE_STRIP_ERROR_STRINGS

# Select softfp or hardfp floating point. Default is softfp.
VFP_SELECT+=hardfp

ifeq (cm33, $(BENCHMARK_CPU))
# Include Audio benchmarking files
include ../audiomark.mk
DEFINES+=BENCHMARK_CPU_CM33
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

# Additional / custom C compiler flags.
#
# NOTE: Includes and defines should use the INCLUDES and DEFINES variable
# above.
ifeq (LLVM_ARM, $(TOOLCHAIN))
CFLAGS+=-O3 -funroll-loops -fomit-frame-pointer 
else ifeq (ARM, $(TOOLCHAIN))
CFLAGS+=-fno-rtti -funsigned-char -fshort-enums -fshort-wchar -gdwarf-4 -Ofast -ffunction-sections -ffast-math
endif

# Additional / custom C++ compiler flags.
#
# NOTE: Includes and defines should use the INCLUDES and DEFINES variable
# above.
ifeq (LLVM_ARM, $(TOOLCHAIN))
CXXFLAGS+=-O3 -funroll-loops -fomit-frame-pointer 
else ifeq (ARM, $(TOOLCHAIN))
CXXFLAGS+=-fno-rtti -funsigned-char -fshort-enums -fshort-wchar -gdwarf-4 -Ofast -ffunction-sections -ffast-math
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
LINKER_SCRIPT=$(wildcard ../bsps/TARGET_$(TARGET)/COMPONENT_CM33/TOOLCHAIN_$(TOOLCHAIN)/linker_npu.*)
else
LINKER_SCRIPT=$(wildcard ../bsps/TARGET_$(TARGET)/COMPONENT_CM33/TOOLCHAIN_$(TOOLCHAIN)/linker_cpu.*)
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
# directory level above the current app directory.
# This is used with CY_GETLIBS_SHARED_NAME variable, which specifies the 
# directory name.
CY_GETLIBS_SHARED_PATH=../..

# Directory name of the shared repo location.
#
CY_GETLIBS_SHARED_NAME=mtb_shared

# Absolute path to the compiler's "bin" directory.
#
# The default depends on the selected TOOLCHAIN (GCC_ARM uses the ModusToolbox
# IDE provided compiler by default).
CY_COMPILER_PATH?=

include $(CY_TOOLS_DIR)/make/start.mk
