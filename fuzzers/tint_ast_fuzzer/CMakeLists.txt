if (NOT (${CMAKE_CXX_COMPILER_ID} MATCHES Clang))
    message(FATAL_ERROR "Libfuzzer is supported only on clang")
endif()

set(PROTOBUF_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/protobufs/tint_ast_fuzzer.proto)

file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/protobufs)

add_custom_command(
        OUTPUT
            ${CMAKE_CURRENT_BINARY_DIR}/protobufs/tint_ast_fuzzer.pb.cc
            ${CMAKE_CURRENT_BINARY_DIR}/protobufs/tint_ast_fuzzer.pb.h
        COMMAND
            "protobuf::protoc" -I=${CMAKE_CURRENT_SOURCE_DIR}/protobufs
            --cpp_out=${CMAKE_CURRENT_BINARY_DIR}/protobufs ${PROTOBUF_SOURCES}
        DEPENDS ${PROTOBUF_SOURCES}
        COMMENT "Generate protobuf sources from proto definition file.")

set(SOURCES
        mt_rng.h
        mutation.h
        mutation_finder.h
        mutation_finders/replace_identifiers.h
        mutations/replace_identifier.h
        mutator.h
        node_id_map.h
        probability_context.h
        protobufs/tint_ast_fuzzer.h
        random_number_generator.h
        ${CMAKE_CURRENT_BINARY_DIR}/protobufs/tint_ast_fuzzer.pb.h)

set(SOURCES ${SOURCES}
        fuzzer.cc
        mt_rng.cc
        mutation.cc
        mutation_finder.cc
        mutation_finders/replace_identifiers.cc
        mutations/replace_identifier.cc
        mutator.cc
        node_id_map.cc
        probability_context.cc
        random_number_generator.cc
        ${CMAKE_CURRENT_BINARY_DIR}/protobufs/tint_ast_fuzzer.pb.cc)

set(SOURCES ${SOURCES}
        ../tint_common_fuzzer.cc
        ../tint_common_fuzzer.h)

set(TARGET_NAME tint_ast_fuzzer)

set_source_files_properties(${CMAKE_CURRENT_BINARY_DIR}/protobufs/tint_ast_fuzzer.pb.cc PROPERTIES COMPILE_FLAGS -w)
set_source_files_properties(fuzzer.cc PROPERTIES COMPILE_FLAGS -Wno-missing-prototypes)

add_executable(${TARGET_NAME} ${SOURCES})
target_link_libraries(${TARGET_NAME} PUBLIC libtint-fuzz protobuf::libprotobuf)
tint_default_compile_options(${TARGET_NAME})
target_compile_definitions(${TARGET_NAME} PRIVATE CUSTOM_MUTATOR)
target_include_directories(${TARGET_NAME} PRIVATE ${CMAKE_BINARY_DIR})
