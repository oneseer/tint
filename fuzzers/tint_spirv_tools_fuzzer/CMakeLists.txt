set(SOURCES
        cli.cc
        context.cc
        fuzzer.cc
        mutator.cc
        mutator_cache.cc
        spirv_fuzz_mutator.cc
        spirv_reduce_mutator.cc
        util.cc)

set(SOURCES ${SOURCES}
        cli.h
        context.h
        mutator.h
        mutator_cache.h
        spirv_fuzz_mutator.h
        spirv_reduce_mutator.h
        util.h)

set(SOURCES ${SOURCES}
        ../tint_common_fuzzer.h
        ../tint_common_fuzzer.cc)

set(NAME tint_spirv_tools_fuzzer)

add_executable(${NAME} ${SOURCES})
target_link_libraries(${NAME} libtint-fuzz SPIRV-Tools-fuzz SPIRV-Tools-reduce)
tint_default_compile_options(${NAME})
target_compile_options(${NAME} PRIVATE
        -Wno-missing-prototypes
        -Wno-zero-as-null-pointer-constant
        -Wno-reserved-id-macro
        -Wno-sign-conversion
        -Wno-extra-semi-stmt
        -Wno-inconsistent-missing-destructor-override
        -Wno-newline-eof
        -Wno-old-style-cast
        -Wno-weak-vtables)
target_include_directories(${NAME} PRIVATE
        ${spirv-tools_SOURCE_DIR}
        ${spirv-tools_BINARY_DIR})
target_compile_definitions(${NAME} PUBLIC CUSTOM_MUTATOR)
