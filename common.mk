################################################################################
# \file common.mk
# \version 1.0
#
# \brief
# Settings shared across all projects.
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

MTB_TYPE=PROJECT

# Target board/hardware (BSP).
# To change the target, it is recommended to use the Library manager
# ('make library-manager' from command line), which will also update 
# Eclipse IDE launch configurations.
TARGET=KIT_PSE84_EVAL_EPC2

# Name of toolchain to use. Options include:
#
# ARM     -- ARM Compiler (must be installed separately)
# LLVM_ARM	-- LLVM Embedded Toolchain (must be installed separately)
#
# See also: CY_COMPILER_PATH below
TOOLCHAIN=ARM

ifeq ($(TOOLCHAIN),ARM)
#   Uncomment after importing the project and set path or set this variable as env variable in the PC.
#   CY_COMPILER_ARM_DIR=[path]
endif

ifeq ($(TOOLCHAIN),LLVM_ARM)
#   Uncomment after importing the project and set path or set this variable as env variable in the PC.
#   CY_COMPILER_LLVM_ARM_DIR=[path]
endif

MTB_SUPPORTED_TOOLCHAINS?=LLVM_ARM ARM

# Default build configuration. Options include:
#
# Debug -- build with minimal optimizations, focus on debugging.
# Release -- build with full optimizations
# Custom -- build with custom configuration, set the optimization flag in CFLAGS
# 
# If CONFIG is manually edited, ensure to update or regenerate 
# launch configurations for your IDE.
CONFIG=Custom

ifneq ($(CONFIG),Custom)
$(error This code example supports only the "Custom" CONFIG option)
endif

# Config file for postbuild sign and merge operations.
# NOTE: Check the JSON file for the command parameters
COMBINE_SIGN_JSON?=configs/boot_with_extended_boot.json

# Chose how to run the inference engine
# NPU
# CPU
ENGINE_TYPE=NPU

# Choose which CPU to run the audio benchmarking
# cm33
# cm55
BENCHMARK_CPU=cm55

# If using CM55, choose where to place the HEAP
# dtcm   - place the HEAP in the DTCM
# socmem - place the HEAP in the SOCMEM
CM55_HEAP=dtcm

# If using CM55, use the Helium instructions
# true   - enable the Helium instructions on audio benchmarking
# false  - disable the Helium instructions on audio benchmarking
CM55_HELIUM=true

include ../common_app.mk
