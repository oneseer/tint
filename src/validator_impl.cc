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

#include "src/validator_impl.h"

namespace tint {

ValidatorImpl::ValidatorImpl() = default;

ValidatorImpl::~ValidatorImpl() = default;

void ValidatorImpl::set_error(const Source& src, const std::string& msg) {
  error_ += "Validation: " + std::to_string(src.line) + ":" +
            std::to_string(src.column) + ": " + msg + "\n";
}

bool ValidatorImpl::Validate(const ast::Module& module) {
  bool result = true;
  if (!CheckImports(module))
<<<<<<< Updated upstream
=======
    result = false;

  if (!ValidateFunctions(module.functions()))
    result = false;

  return result;
}

bool ValidatorImpl::ValidateFunctions(const ast::FunctionList& funcs) {
  for (const auto& func : funcs) {
    if (!ValidateFunction(*(func.get()))) {
      return false;
    }
  }
  return true;
}

bool ValidatorImpl::ValidateFunction(const ast::Function& func) {
  if (!ValidateStatements(func.body()))
>>>>>>> Stashed changes
    return false;
  return true;
}

<<<<<<< Updated upstream
=======
bool ValidatorImpl::ValidateStatements(const ast::StatementList& stmts) {
  for (const auto& stmt : stmts) {
    if (!ValidateAssign(*(stmt.get()))) {
      return false;
    }
  }
  return true;
}

bool ValidatorImpl::ValidateStatement(const ast::Statement& stmt) {
  if (stmt.IsAssign() && ValidateAssign(stmt.AsAssign()))
    return false;

  return true;
}

bool ValidatorImpl::ValidateAssign(const ast::AssignStatement& a) {
  std::cout << "line 67\n";
  std::cout << a.lhs()->result_type() << "\n";
  std::cout << a.rhs()->result_type() << "\n";

  std::cout << a.lhs()->result_type()->type_name() << "\n";
  std::cout << a.rhs()->result_type()->type_name() << "\n";

  if (a.lhs()->result_type()->type_name() !=
      a.rhs()->result_type()->type_name()) {
    set_error(stmt.source(),
              "v-000x: cannot assign " + a.rhs()->result_type()->type_name() +
                  " to " +
                  a.lhs()->result_type()->type_name());  //+ stmt.path());
    return false;
    // TODO(sarahM0): if retult_type is vector check if sizes are equal
  }

  if (a.lhs()->is_const()) {
    set_error(a.source(),
              "v-0021: cannot re-assign constant " + a.lhs()->AsConstant());
  }
  if (a.rhs()->IsBinary()) {
    std::cout << "here2\n";
    return ValidateBinary((*(a.rhs()->AsBinary())));
  }

  std::cout << "here 4\n";
  return true;
}

bool ValidatorImpl::ValidateBinary(const ast::BinaryExpression& exp) {
  assert(exp.IsBinary());
  if (exp.IsAdd()) {
    return ValidateAdd(exp);
  }
  return true;
}

bool ValidatorImpl::ValidateAdd(const ast::BinaryExpression& exp) {
  assert(exp.IsAdd());
  auto* lhs = exp.lhs();
  auto* rhs = exp.rhs();

  if (!(lhs->IsIdentifier()) || !(rhs->IsIdentifier())) {
    // TODO(sarahM0): add validation rules for non-identifier exp
    return true;
  }

  if (lhs->result_type() != rhs->result_type()) {
    return false;
  }
  if (lhs->result_type()->IsVector()) {
    auto* lhs_type = lhs->result_type()->AsVector();
    auto* rhs_type = rhs->result_type()->AsVector();
    if (lhs_type->size() != rhs_type->size()) {
      return false;
    }
    if (lhs_type->type() != rhs_type->type()) {
      return false;
    }
    auto* vector_type = lhs_type->type();
    if (!(vector_type->IsF32() || vector_type->IsI32() ||
          vector_type->IsU32())) {
      return false;
    }
  }

  auto* ltype = lhs->result_type();
  if (!(ltype->IsF32() || ltype->IsU32() || ltype->IsI32())) {
    return false;
  }

  return true;
}

>>>>>>> Stashed changes
bool ValidatorImpl::CheckImports(const ast::Module& module) {
  for (const auto& import : module.imports()) {
    if (import->path() != "GLSL.std.450") {
      set_error(import->source(), "v-0001: unknown import: " + import->path());
      return false;
    }
  }
  return true;
}

}  // namespace tint
