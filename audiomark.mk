################################################################################
# \file audiomark.mk
# \version 1.0
#
# \brief
# Settings shared across CM33 and CM55 projects.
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

# Add shared SOURCES and INCLUDES
SOURCES+=$(wildcard ../audiomark/ports/barebones/*.c)
INCLUDES+=../audiomark/ports/barebones/

# Ignore AudioMark related files
CY_IGNORE+=../../mtb_shared/eembc/audiomark/main/
CY_IGNORE+=../../mtb_shared/eembc/audiomark/main/ports/

# Add AudioMark only relevant benchmark code
SOURCES+=../../mtb_shared/eembc/audiomark/main/src/ee_abf_f32.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/src/ee_abf_f32_tables.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/src/ee_aec_f32.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/src/ee_anr_f32.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/src/ee_mfcc_f32.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/src/ee_mfcc_f32_tables.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/src/ee_nn_tables.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/src/ee_kws.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/lib/speexdsp/libspeexdsp/mdf.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/lib/speexdsp/libspeexdsp/preprocess.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/lib/speexdsp/libspeexdsp/filterbank.c
SOURCES+=../../mtb_shared/eembc/audiomark/main/lib/speexdsp/libspeexdsp/fftwrap.c

INCLUDES+=../../mtb_shared/eembc/audiomark/main/src/
INCLUDES+=../../mtb_shared/eembc/audiomark/main/lib/speexdsp/libspeexdsp/
INCLUDES+=../../mtb_shared/eembc/audiomark/main/lib/speexdsp/include/
INCLUDES+=../../mtb_shared/eembc/audiomark/main/lib/speexdsp/include/speex/

# Add the TEST and MAIN components code
ifneq ($(filter TEST_ABF, $(COMPONENTS)),)
SOURCES+=$(wildcard ../audiomark/tests/COMPONENT_TEST_ABF/*.c)
endif

ifneq ($(filter TEST_AEC, $(COMPONENTS)),)
SOURCES+=$(wildcard ../audiomark/tests/COMPONENT_TEST_AEC/*.c)
endif

ifneq ($(filter TEST_ANR, $(COMPONENTS)),)
SOURCES+=$(wildcard ../audiomark/tests/COMPONENT_TEST_ANR/*.c)
endif

ifneq ($(filter TEST_KWS, $(COMPONENTS)),)
SOURCES+=$(wildcard ../audiomark/tests/COMPONENT_TEST_KWS/*.c)
endif

ifneq ($(filter TEST_MFCC, $(COMPONENTS)),)
SOURCES+=$(wildcard ../audiomark/tests/COMPONENT_TEST_MFCC/*.c)
endif

ifneq ($(filter MAIN, $(COMPONENTS)),)
SOURCES+=../../mtb_shared/eembc/audiomark/main/src/ee_audiomark.c
endif


ifeq (NPU, $(ENGINE_TYPE))
	ifeq (cm55, $(BENCHMARK_CPU))
	SOURCES+=$(wildcard ../audiomark/ports/barebones/COMPONENT_U55/*.c)
	INCLUDES+=../audiomark/ports/barebones/COMPONENT_U55/
	else
		ifneq ($(filter ML_TFLM_LESS, $(COMPONENTS)),)
		SOURCES+=$(wildcard ../audiomark/ports/barebones/COMPONENT_NNLITE2/COMPONENT_ML_TFLM_LESS/*.cpp)
		INCLUDES+=../audiomark/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM_LESS/
		else
		SOURCES+=$(wildcard ../audiomark/ports/barebones/COMPONENT_NNLITE2/COMPONENT_ML_TFLM/*.c)
		INCLUDES+=../audiomark/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM/
		endif
	endif
else
	ifeq (cm55, $(BENCHMARK_CPU))
	SOURCES+=$(wildcard ../audiomark/ports/barebones/COMPONENT_ML_CM55_ONLY/*.c)
	INCLUDES+=../audiomark/ports/barebones/COMPONENT_ML_CM55_ONLY/
	else
		ifneq ($(filter ML_TFLM_LESS, $(COMPONENTS)),)
		SOURCES+=$(wildcard ../audiomark/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM_LESS/*.cpp)
		INCLUDES+=../audiomark/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM_LESS/
		else
		SOURCES+=$(wildcard ../audiomark/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM/*.c)
		INCLUDES+=../audiomark/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM/
		endif
	endif
endif