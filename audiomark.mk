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

# Resolve AudioMark root for local and shared dependency layouts.
AUDIOMARK_LOCAL_ROOT:=../audiomark
AUDIOMARK_SHARED_ROOT:=$(CY_GETLIBS_SHARED_PATH)/$(CY_GETLIBS_SHARED_NAME)/eembc/audiomark
AUDIOMARK_SHARED_MAIN_ROOT:=$(AUDIOMARK_SHARED_ROOT)/main

ifneq ($(wildcard $(AUDIOMARK_LOCAL_ROOT)/src/ee_abf_f32.c),)
AUDIOMARK_ROOT:=$(AUDIOMARK_LOCAL_ROOT)
else ifneq ($(wildcard $(SEARCH_audiomark)/src/ee_abf_f32.c),)
AUDIOMARK_ROOT:=$(SEARCH_audiomark)
else ifneq ($(wildcard $(SEARCH_audiomark)/main/src/ee_abf_f32.c),)
AUDIOMARK_ROOT:=$(SEARCH_audiomark)/main
else ifneq ($(wildcard $(AUDIOMARK_SHARED_ROOT)/src/ee_abf_f32.c),)
AUDIOMARK_ROOT:=$(AUDIOMARK_SHARED_ROOT)
else ifneq ($(wildcard $(AUDIOMARK_SHARED_MAIN_ROOT)/src/ee_abf_f32.c),)
AUDIOMARK_ROOT:=$(AUDIOMARK_SHARED_MAIN_ROOT)
else
AUDIOMARK_ROOT:=$(SEARCH_audiomark)
$(warning AudioMark sources not found during makefile parse. Checked $(AUDIOMARK_LOCAL_ROOT), $(SEARCH_audiomark), and $(AUDIOMARK_SHARED_ROOT). Continuing to allow import; run library-manager/getlibs before build.)
endif

# Some local checkouts contain only an overlay with ports/tests while sources
# come from shared dependencies. Use local ports when present.
ifneq ($(wildcard $(AUDIOMARK_LOCAL_ROOT)/ports/barebones/retarget_io_init.h),)
AUDIOMARK_PORTS_ROOT:=$(AUDIOMARK_LOCAL_ROOT)
else
AUDIOMARK_PORTS_ROOT:=$(AUDIOMARK_ROOT)
endif

# Add shared SOURCES and INCLUDES
SOURCES+=$(wildcard $(AUDIOMARK_PORTS_ROOT)/ports/barebones/*.c)
INCLUDES+=$(AUDIOMARK_PORTS_ROOT)/ports/barebones/

# Ignore AudioMark related files
CY_IGNORE+=$(AUDIOMARK_ROOT)
CY_IGNORE+=$(AUDIOMARK_ROOT)/ports
CY_IGNORE+=$(AUDIOMARK_ROOT)/lib/speexdsp/doc

# Add AudioMark only relevant benchmark code
SOURCES+=$(AUDIOMARK_ROOT)/src/ee_abf_f32.c
SOURCES+=$(AUDIOMARK_ROOT)/src/ee_abf_f32_tables.c
SOURCES+=$(AUDIOMARK_ROOT)/src/ee_aec_f32.c
SOURCES+=$(AUDIOMARK_ROOT)/src/ee_anr_f32.c
SOURCES+=$(AUDIOMARK_ROOT)/src/ee_mfcc_f32.c
SOURCES+=$(AUDIOMARK_ROOT)/src/ee_mfcc_f32_tables.c
SOURCES+=$(AUDIOMARK_ROOT)/src/ee_nn_tables.c
SOURCES+=$(AUDIOMARK_ROOT)/src/ee_kws.c
SOURCES+=$(AUDIOMARK_ROOT)/lib/speexdsp/libspeexdsp/mdf.c
SOURCES+=$(AUDIOMARK_ROOT)/lib/speexdsp/libspeexdsp/preprocess.c
SOURCES+=$(AUDIOMARK_ROOT)/lib/speexdsp/libspeexdsp/filterbank.c
SOURCES+=$(AUDIOMARK_ROOT)/lib/speexdsp/libspeexdsp/fftwrap.c

INCLUDES+=$(AUDIOMARK_ROOT)/src/
INCLUDES+=$(AUDIOMARK_ROOT)/lib/speexdsp/libspeexdsp/
INCLUDES+=$(AUDIOMARK_ROOT)/lib/speexdsp/include/
INCLUDES+=$(AUDIOMARK_ROOT)/lib/speexdsp/include/speex/

# Add the TEST and MAIN components code
ifneq ($(filter TEST_ABF, $(COMPONENTS)),)
SOURCES+=$(wildcard $(AUDIOMARK_ROOT)/tests/COMPONENT_TEST_ABF/*.c)
endif

ifneq ($(filter TEST_AEC, $(COMPONENTS)),)
SOURCES+=$(wildcard $(AUDIOMARK_ROOT)/tests/COMPONENT_TEST_AEC/*.c)
endif

ifneq ($(filter TEST_ANR, $(COMPONENTS)),)
SOURCES+=$(wildcard $(AUDIOMARK_ROOT)/tests/COMPONENT_TEST_ANR/*.c)
endif

ifneq ($(filter TEST_KWS, $(COMPONENTS)),)
SOURCES+=$(wildcard $(AUDIOMARK_ROOT)/tests/COMPONENT_TEST_KWS/*.c)
endif

ifneq ($(filter TEST_MFCC, $(COMPONENTS)),)
SOURCES+=$(wildcard $(AUDIOMARK_ROOT)/tests/COMPONENT_TEST_MFCC/*.c)
endif

ifneq ($(filter MAIN, $(COMPONENTS)),)
SOURCES+=$(AUDIOMARK_ROOT)/src/ee_audiomark.c
endif


ifeq (NPU, $(ENGINE_TYPE))
	ifeq (cm55, $(BENCHMARK_CPU))
	SOURCES+=$(wildcard $(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_U55/*.c)
	INCLUDES+=$(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_U55/
	else
		ifneq ($(filter ML_TFLM_LESS, $(COMPONENTS)),)
		SOURCES+=$(wildcard $(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_NNLITE2/COMPONENT_ML_TFLM_LESS/*.cpp)
		INCLUDES+=$(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM_LESS/
		else
		SOURCES+=$(wildcard $(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_NNLITE2/COMPONENT_ML_TFLM/*.c)
		INCLUDES+=$(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM/
		endif
	endif
else
	ifeq (cm55, $(BENCHMARK_CPU))
	SOURCES+=$(wildcard $(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_ML_CM55_ONLY/*.c)
	INCLUDES+=$(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_ML_CM55_ONLY/
	else
		ifneq ($(filter ML_TFLM_LESS, $(COMPONENTS)),)
		SOURCES+=$(wildcard $(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM_LESS/*.cpp)
		INCLUDES+=$(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM_LESS/
		else
		SOURCES+=$(wildcard $(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM/*.c)
		INCLUDES+=$(AUDIOMARK_PORTS_ROOT)/ports/barebones/COMPONENT_ML_CM33_ONLY/COMPONENT_ML_TFLM/
		endif
	endif
endif