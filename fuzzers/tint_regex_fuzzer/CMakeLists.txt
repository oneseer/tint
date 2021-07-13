# Copyright 2021 The Tint Authors.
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

set(FUZZER_SOURCES
        custom_mutator.cc
        wgsl_mutator.cc
        wgsl_mutator.h
        ../tint_common_fuzzer.h
        ../tint_common_fuzzer.cc)

add_executable(tint_regex_fuzzer ${FUZZER_SOURCES})
add_library(re2 STATIC IMPORTED)
set_property(TARGET re2 PROPERTY
             IMPORTED_LOCATION "/home/emi/Desktop/re2/obj/libre2.a")

target_compile_options(tint_regex_fuzzer PRIVATE
-Wno-missing-prototypes)

target_link_libraries(tint_regex_fuzzer libtint-fuzz)
target_link_libraries(tint_regex_fuzzer re2)
tint_default_compile_options(tint_regex_fuzzer)
target_compile_definitions(tint_regex_fuzzer PUBLIC CUSTOM_MUTATOR)