// Copyright 2021 The Tint Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#if TINT_BUILD_SPV_READER
#include "spirv-tools/libspirv.hpp"
#endif  // TINT_BUILD_SPV_READER

#include "tint/tint.h"

namespace {

[[noreturn]] void TintInternalCompilerErrorReporter(
    const tint::diag::List& diagnostics) {
  auto printer = tint::diag::Printer::create(stderr, true);
  tint::diag::Formatter{}.format(diagnostics, printer.get());
  exit(1);
}

enum class Format {
  kNone = -1,
  kSpirv,
  kSpvAsm,
  kWgsl,
  kMsl,
  kHlsl,
};

struct Options {
  bool show_help = false;

  std::string input_filename;

  Format format = Format::kNone;

  uint32_t num_runs = 10;
};

const char kUsage[] = R"(Usage: tint [options] <input-file>

 options:
  --format <spirv|spvasm|wgsl|msl|hlsl>  -- Output format.
                               If not provided, will be inferred from output
                               filename extension:
                                   .spvasm -> spvasm
                                   .spv    -> spirv
                                   .wgsl   -> wgsl
                                   .metal  -> msl
                                   .hlsl   -> hlsl
                               If none matches, then default to SPIR-V assembly.
  -n <N>                    -- Number of runs (default: 10)
  -h                        -- This help text)";

#ifdef _MSC_VER
#pragma warning(disable : 4068; suppress : 4100)
#endif
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-parameter"
Format parse_format(const std::string& fmt) {
#pragma clang diagnostic pop
#ifdef _MSC_VER
#pragma warning(default : 4068)
#endif

#if TINT_BUILD_SPV_WRITER
  if (fmt == "spirv")
    return Format::kSpirv;
  if (fmt == "spvasm")
    return Format::kSpvAsm;
#endif  // TINT_BUILD_SPV_WRITER

#if TINT_BUILD_WGSL_WRITER
  if (fmt == "wgsl")
    return Format::kWgsl;
#endif  // TINT_BUILD_WGSL_WRITER

#if TINT_BUILD_MSL_WRITER
  if (fmt == "msl")
    return Format::kMsl;
#endif  // TINT_BUILD_MSL_WRITER

#if TINT_BUILD_HLSL_WRITER
  if (fmt == "hlsl")
    return Format::kHlsl;
#endif  // TINT_BUILD_HLSL_WRITER

  return Format::kNone;
}

bool ParseArgs(const std::vector<std::string>& args, Options* opts) {
  for (size_t i = 1; i < args.size(); ++i) {
    const std::string& arg = args[i];
    if (arg == "--format") {
      ++i;
      if (i >= args.size()) {
        std::cerr << "Missing value for --format argument." << std::endl;
        return false;
      }
      opts->format = parse_format(args[i]);

      if (opts->format == Format::kNone) {
        std::cerr << "Unknown output format: " << args[i] << std::endl;
        return false;
      }
    } else if (arg == "-n" || arg == "--num-runs") {
      ++i;
      if (i >= args.size()) {
        std::cerr << "Missing value for " << arg << std::endl;
        return false;
      }
      // TODO: Better parsing
      opts->num_runs = atoi(args[i].c_str());
    } else if (arg == "-h" || arg == "--help") {
      opts->show_help = true;
    } else if (!arg.empty()) {
      if (arg[0] == '-') {
        std::cerr << "Unrecognized option: " << arg << std::endl;
        return false;
      }
      if (!opts->input_filename.empty()) {
        std::cerr << "More than one input file specified: '"
                  << opts->input_filename << "' and '" << arg << "'"
                  << std::endl;
        return false;
      }
      opts->input_filename = arg;
    }
  }
  return true;
}

/// Copies the content from the file named `input_file` to `buffer`,
/// assuming each element in the file is of type `T`.  If any error occurs,
/// writes error messages to the standard error stream and returns false.
/// Assumes the size of a `T` object is divisible by its required alignment.
/// @returns true if we successfully read the file.
template <typename T>
bool ReadFile(const std::string& input_file, std::vector<T>* buffer) {
  if (!buffer) {
    std::cerr << "The buffer pointer was null" << std::endl;
    return false;
  }

  FILE* file = nullptr;
#if defined(_MSC_VER)
  fopen_s(&file, input_file.c_str(), "rb");
#else
  file = fopen(input_file.c_str(), "rb");
#endif
  if (!file) {
    std::cerr << "Failed to open " << input_file << std::endl;
    return false;
  }

  fseek(file, 0, SEEK_END);
  uint64_t tell_file_size = static_cast<uint64_t>(ftell(file));
  if (tell_file_size <= 0) {
    std::cerr << "Input file of incorrect size: " << input_file << std::endl;
    fclose(file);
    return {};
  }
  const auto file_size = static_cast<size_t>(tell_file_size);
  if (0 != (file_size % sizeof(T))) {
    std::cerr << "File " << input_file
              << " does not contain an integral number of objects: "
              << file_size << " bytes in the file, require " << sizeof(T)
              << " bytes per object" << std::endl;
    fclose(file);
    return false;
  }
  fseek(file, 0, SEEK_SET);

  buffer->clear();
  buffer->resize(file_size / sizeof(T));

  size_t bytes_read = fread(buffer->data(), 1, file_size, file);
  fclose(file);
  if (bytes_read != file_size) {
    std::cerr << "Failed to read " << input_file << std::endl;
    return false;
  }

  return true;
}

class tint_timer {
 public:
  tint_timer(std::string name) : m_name(name) {}

  ~tint_timer() {
    double average = m_count ? (m_total_time / 1.0e6) / m_count : 0.0;
    printf("%.2f ms -> %s (%d blocks, avg %.3f ms)\n", m_total_time / 1.0e6,
           m_name.c_str(), m_count.load(), average);
  }

  void add_time(long nanoseconds) {
    m_total_time += nanoseconds;
    m_count++;
  }

 private:
  std::string m_name;
  std::atomic<long> m_total_time{0};
  std::atomic<int> m_count{0};
};

class tint_unscoped_timer {
 public:
  tint_unscoped_timer(tint_timer& timer) : m_timer(timer) {}

  void start() { m_start_time = std::chrono::steady_clock::now(); }

  void stop() {
    auto elapsed = std::chrono::steady_clock::now() - m_start_time;
    auto nanoseconds =
        std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed);
    m_timer.add_time(nanoseconds.count());
  }

 private:
  [[maybe_unused]] tint_timer& m_timer;
  std::chrono::steady_clock::time_point m_start_time;
};

class tint_scoped_timer {
 public:
  tint_scoped_timer(tint_timer& timer) : m_timer(timer) { m_timer.start(); }
  ~tint_scoped_timer() { m_timer.stop(); }

 private:
  tint_unscoped_timer m_timer;
};

}  // namespace

#define TINT_TIMED_BLOCK(name, description)   \
  static tint_timer name##timer(description); \
  tint_scoped_timer name##timed_scope(name##timer)

#define TINT_TIMED_FUNCTION TINT_TIMED_BLOCK(__func__, __func__)

#define TINT_UNSCOPED_TIMER(name, description) \
  static tint_timer name##timer(description);  \
  tint_unscoped_timer name(name##timer);       \
  name

int main(int argc, const char** argv) {
  std::vector<std::string> args(argv, argv + argc);
  Options options;

  tint::SetInternalCompilerErrorReporter(&TintInternalCompilerErrorReporter);

  if (!ParseArgs(args, &options)) {
    std::cerr << "Failed to parse arguments." << std::endl;
    return 1;
  }

  if (options.show_help) {
    std::cout << kUsage << std::endl;
    return 0;
  }

  if (options.format == Format::kNone) {
    std::cerr << "Missing output format." << std::endl;
    return 1;
  }

  // Load source file.
#if TINT_BUILD_WGSL_READER
  std::vector<uint8_t> source_data_u8;
  if (!ReadFile<uint8_t>(options.input_filename, &source_data_u8)) {
    return 1;
  }
#endif  // TINT_BUILD_WGSL_READER

#if TINT_BUILD_SPV_READER
  std::vector<uint32_t> source_data_u32;
  if (options.input_filename.substr(options.input_filename.size() - 4) ==
      ".spv") {
    if (!ReadFile<uint32_t>(options.input_filename, &source_data_u32)) {
      return 1;
    }
  }
#endif  // TINT_BUILD_SPV_READER

  auto diag_printer = tint::diag::Printer::create(stderr, true);
  tint::diag::Formatter diag_formatter;

  for (uint32_t i = 0; i < options.num_runs; i++) {
    TINT_TIMED_BLOCK(total, "total compile time");

    std::unique_ptr<tint::Program> program;
    std::unique_ptr<tint::Source::File> source_file;

    {
      TINT_TIMED_BLOCK(parsing, "parsing");

#if TINT_BUILD_WGSL_READER
      if (options.input_filename.size() > 5 &&
          options.input_filename.substr(options.input_filename.size() - 5) ==
              ".wgsl") {
        source_file = std::make_unique<tint::Source::File>(
            options.input_filename,
            std::string(source_data_u8.begin(), source_data_u8.end()));
        program = std::make_unique<tint::Program>(
            tint::reader::wgsl::Parse(source_file.get()));
      }
#endif  // TINT_BUILD_WGSL_READER

#if TINT_BUILD_SPV_READER
      // Handle SPIR-V binary input, in files ending with .spv
      if (options.input_filename.size() > 4 &&
          options.input_filename.substr(options.input_filename.size() - 4) ==
              ".spv") {
        program = std::make_unique<tint::Program>(
            tint::reader::spirv::Parse(source_data_u32));
      }
      // Handle SPIR-V assembly input, in files ending with .spvasm
      if (options.input_filename.size() > 7 &&
          options.input_filename.substr(options.input_filename.size() - 7) ==
              ".spvasm") {
        std::vector<char> text;
        if (!ReadFile<char>(options.input_filename, &text)) {
          return 1;
        }
        // Use Vulkan 1.1, since this is what Tint, internally, is expecting.
        spvtools::SpirvTools tools(SPV_ENV_VULKAN_1_1);
        tools.SetMessageConsumer([](spv_message_level_t, const char*,
                                    const spv_position_t& pos,
                                    const char* msg) {
          std::cerr << (pos.line + 1) << ":" << (pos.column + 1) << ": " << msg
                    << std::endl;
        });
        std::vector<uint32_t> data;
        if (!tools.Assemble(text.data(), text.size(), &data,
                            SPV_TEXT_TO_BINARY_OPTION_PRESERVE_NUMERIC_IDS)) {
          return 1;
        }
        program =
            std::make_unique<tint::Program>(tint::reader::spirv::Parse(data));
      }
#endif  // TINT_BUILD_SPV_READER
    }

    if (!program) {
      std::cerr << "Failed to create reader for input file: "
                << options.input_filename << std::endl;
      return 1;
    }
    if (!program->IsValid()) {
      diag_formatter.format(program->Diagnostics(), diag_printer.get());
      return 1;
    }

    {
      TINT_TIMED_BLOCK(transforms, "transforms");
      tint::transform::Manager transform_manager;
      tint::transform::DataMap transform_inputs;

      switch (options.format) {
#if TINT_BUILD_SPV_WRITER
        case Format::kSpirv:
        case Format::kSpvAsm:
          transform_manager.append(std::make_unique<tint::transform::Spirv>());
          transform_inputs.Add<tint::transform::Spirv::Config>(true);
          break;
#endif  // TINT_BUILD_SPV_WRITER
#if TINT_BUILD_MSL_WRITER
        case Format::kMsl: {
          tint::transform::Renamer::Config renamer_config{
              tint::transform::Renamer::Target::kMslKeywords};
          transform_manager.append(
              std::make_unique<tint::transform::Renamer>(renamer_config));
          transform_manager.append(std::make_unique<tint::transform::Msl>());
          break;
        }
#endif  // TINT_BUILD_MSL_WRITER
#if TINT_BUILD_HLSL_WRITER
        case Format::kHlsl: {
          tint::transform::Renamer::Config renamer_config{
              tint::transform::Renamer::Target::kHlslKeywords};
          transform_manager.append(
              std::make_unique<tint::transform::Renamer>(renamer_config));
          transform_manager.append(std::make_unique<tint::transform::Hlsl>());
          break;
        }
#endif  // TINT_BUILD_HLSL_WRITER
        default:
          break;
      }

      auto out =
          transform_manager.Run(program.get(), std::move(transform_inputs));
      if (!out.program.IsValid()) {
        diag_formatter.format(out.program.Diagnostics(), diag_printer.get());
        return 1;
      }

      *program = std::move(out.program);
    }

    std::unique_ptr<tint::writer::Writer> writer;

#if TINT_BUILD_SPV_WRITER
    if (options.format == Format::kSpirv || options.format == Format::kSpvAsm) {
      writer = std::make_unique<tint::writer::spirv::Generator>(program.get());
    }
#endif  // TINT_BUILD_SPV_WRITER

#if TINT_BUILD_WGSL_WRITER
    if (options.format == Format::kWgsl) {
      writer = std::make_unique<tint::writer::wgsl::Generator>(program.get());
    }
#endif  // TINT_BUILD_WGSL_WRITER

#if TINT_BUILD_MSL_WRITER
    if (options.format == Format::kMsl) {
      writer = std::make_unique<tint::writer::msl::Generator>(program.get());
    }
#endif  // TINT_BUILD_MSL_WRITER

#if TINT_BUILD_HLSL_WRITER
    if (options.format == Format::kHlsl) {
      writer = std::make_unique<tint::writer::hlsl::Generator>(program.get());
    }
#endif  // TINT_BUILD_HLSL_WRITER

    if (!writer) {
      std::cerr << "Unknown output format specified" << std::endl;
      return 1;
    }

    {
      TINT_TIMED_BLOCK(generation, "generation");
      if (!writer->Generate()) {
        std::cerr << "Failed to generate: " << writer->error() << std::endl;
        return 1;
      }
    }
  }

  return 0;
}
