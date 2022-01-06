// Copyright 2022 The Tint Authors.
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

#ifndef SRC_EXPORT_H_
#define SRC_EXPORT_H_

#if defined(TINT_SHARED_LIBRARY)

#if defined(_WIN32)
#define TINT_API __declspec(dllexport)
#else  // defined(_WIN32)
#define TINT_API __attribute__((visibility("default")))
#endif  // defined(_WIN32)

#else  // defined(TINT_SHARED_LIBRARY)

#define TINT_API

#endif  // defined(TINT_SHARED_LIBRARY)

#endif  // SRC_EXPORT_H_
