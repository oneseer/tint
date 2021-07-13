// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include "fuzzers/tint_spirv_tools_fuzzer/wgsl_mutator.h"
#include "fuzzers/tint_common_fuzzer.h"
#include <iostream>
#include <random>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *Data, size_t Size){
    tint::fuzzers::CommonFuzzer fuzzer(tint::fuzzers::InputFormat::kWGSL, tint::fuzzers::OutputFormat::kSpv);
    fuzzer.Run(Data, Size);
    return 0;
}

extern "C" size_t LLVMFuzzerCustomMutator(uint8_t *Data, size_t Size, 
                                          size_t, unsigned int Seed) {
    
    std::vector<std::string> delimiters{"[]","{}","()","<>",";;","::"};
	std::mt19937 generator(Seed);
    return fuzz_enclosed_regions(Data, Size, delimiters, generator);
}
