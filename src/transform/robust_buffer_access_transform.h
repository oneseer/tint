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

#ifndef SRC_TRANSFORM_ROBUST_BUFFER_ACCESS_TRANSFORM_H_
#define SRC_TRANSFORM_ROBUST_BUFFER_ACCESS_TRANSFORM_H_

#include "src/context.h"
#include "src/ast/module.h"
#include "src/ast/statement.h"
#include "src/ast/expression.h"
#include "src/ast/array_accessor_expression.h"

#include <string>

namespace tint {
namespace transform {

class RobustBufferAccessTransform {
 public:
  /// Constructor
  /// @param ctx the tint context
  /// @param mod the module transform
  RobustBufferAccessTransform(Context* ctx, ast::Module* mod);
  ~RobustBufferAccessTransform();

  /// @returns true if the transformation was successful
  bool Run();

  /// @returns error messages
  const std::string& error() { return error_; }

 private:
  bool ProcessStatement(ast::Statement* stmt);
  bool ProcessExpression(ast::Expression* expr);
  bool ProcessArrayAccessor(ast::ArrayAccessorExpression* expr);

  Context* ctx_ = nullptr;
  ast::Module* mod_ = nullptr;
  std::string error_;
};

}  // namespace transform
}  // namespace tint

#endif  // SRC_TRANSFORM_ROBUST_BUFFER_ACCESS_TRANSFORM_H_
