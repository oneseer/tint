// Copyright 2020 The Tint Authors.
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

#include "src/diagnostic/printer.h"

#include "gtest/gtest.h"

namespace tint {
namespace diag {
namespace {

using PrinterTest = testing::Test;

TEST_F(PrinterTest, WithColors) {
  auto printer = Printer::create(stdout, true);
  printer->write("Default", Style{Color::Default, false});
  printer->write("Black", Style{Color::Black, false});
  printer->write("Red", Style{Color::Red, false});
  printer->write("Green", Style{Color::Green, false});
  printer->write("Yellow", Style{Color::Yellow, false});
  printer->write("Blue", Style{Color::Blue, false});
  printer->write("Magenta", Style{Color::Magenta, false});
  printer->write("Cyan", Style{Color::Cyan, false});
  printer->write("White", Style{Color::White, false});
}

TEST_F(PrinterTest, BoldWithColors) {
  auto printer = Printer::create(stdout, true);
  printer->write("Default", Style{Color::Default, true});
  printer->write("Black", Style{Color::Black, true});
  printer->write("Red", Style{Color::Red, true});
  printer->write("Green", Style{Color::Green, true});
  printer->write("Yellow", Style{Color::Yellow, true});
  printer->write("Blue", Style{Color::Blue, true});
  printer->write("Magenta", Style{Color::Magenta, true});
  printer->write("Cyan", Style{Color::Cyan, true});
  printer->write("White", Style{Color::White, true});
}

TEST_F(PrinterTest, WithoutColors) {
  auto printer = Printer::create(stdout, false);
  printer->write("Default", Style{Color::Default, false});
  printer->write("Black", Style{Color::Black, false});
  printer->write("Red", Style{Color::Red, false});
  printer->write("Green", Style{Color::Green, false});
  printer->write("Yellow", Style{Color::Yellow, false});
  printer->write("Blue", Style{Color::Blue, false});
  printer->write("Magenta", Style{Color::Magenta, false});
  printer->write("Cyan", Style{Color::Cyan, false});
  printer->write("White", Style{Color::White, false});
}

TEST_F(PrinterTest, BoldWithoutColors) {
  auto printer = Printer::create(stdout, false);
  printer->write("Default", Style{Color::Default, true});
  printer->write("Black", Style{Color::Black, true});
  printer->write("Red", Style{Color::Red, true});
  printer->write("Green", Style{Color::Green, true});
  printer->write("Yellow", Style{Color::Yellow, true});
  printer->write("Blue", Style{Color::Blue, true});
  printer->write("Magenta", Style{Color::Magenta, true});
  printer->write("Cyan", Style{Color::Cyan, true});
  printer->write("White", Style{Color::White, true});
}

}  // namespace
}  // namespace diag
}  // namespace tint
