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

#include "src/inspector.h"

#include "gtest/gtest.h"
#include "src/ast/function.h"
#include "src/ast/pipeline_stage.h"
#include "src/ast/stage_decoration.h"
#include "src/ast/type/u32_type.h"
#include "src/ast/type/void_type.h"
#include "src/ast/workgroup_decoration.h"
#include "src/context.h"

namespace tint {
namespace inspector {
namespace {

class InspectorHelper {
 public:
  InspectorHelper()
      : mod_(std::make_unique<ast::Module>()),
        inspector_(std::make_unique<Inspector>(*mod_)) {}

  void AddFunction(const std::string& name, ast::PipelineStage stage) {
    auto func = std::make_unique<ast::Function>(
        name, ast::VariableList{},
        ctx_.type_mgr().Get(std::make_unique<ast::type::VoidType>()));
    if (stage != ast::PipelineStage::kNone) {
      func->add_decoration(std::make_unique<ast::StageDecoration>(stage));
    }
    last_function_ = func.get();
    mod()->AddFunction(std::move(func));
  }

  void AddWorkGroupSizeToLastFunction(uint32_t x, uint32_t y, uint32_t z) {
    last_function_->add_decoration(
        std::make_unique<ast::WorkgroupDecoration>(x, y, z));
  }

  void AddReferencedVariableToLastFunction(ast::Variable* var) {
    last_function_->add_referenced_module_variable(var);
  }

  void AddAncestorEntryPointToLastFunction(const std::string& name) {
    last_function_->add_ancestor_entry_point(name);
  }

  bool ContainsString(const std::vector<std::string>& vec,
                      const std::string& str) {
    for (auto& s : vec) {
      if (s == str) {
        return true;
      }
    }
    return false;
  }

  Context& ctx() { return ctx_; }
  ast::Module* mod() { return mod_.get(); }
  Inspector* inspector() { return inspector_.get(); }

 private:
  Context ctx_;
  std::unique_ptr<ast::Module> mod_;
  std::unique_ptr<Inspector> inspector_;
  ast::Function* last_function_;
};

class InspectorTest : public InspectorHelper, public testing::Test {};

class InspectorGetEntryPointTest : public InspectorTest {};

TEST_F(InspectorGetEntryPointTest, NoFunctions) {
  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  EXPECT_EQ(0u, result.size());
}

TEST_F(InspectorGetEntryPointTest, NoEntryPoints) {
  AddFunction("foo", ast::PipelineStage::kNone);

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  EXPECT_EQ(0u, result.size());
}

TEST_F(InspectorGetEntryPointTest, OneEntryPoint) {
  AddFunction("foo", ast::PipelineStage::kVertex);

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  EXPECT_EQ(1u, result.size());
  EXPECT_EQ("foo", result[0].name);
  EXPECT_EQ(ast::PipelineStage::kVertex, result[0].stage);
}

TEST_F(InspectorGetEntryPointTest, MultipleEntryPoints) {
  AddFunction("foo", ast::PipelineStage::kVertex);
  AddFunction("bar", ast::PipelineStage::kCompute);

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  EXPECT_EQ(2u, result.size());
  EXPECT_EQ("foo", result[0].name);
  EXPECT_EQ(ast::PipelineStage::kVertex, result[0].stage);
  EXPECT_EQ("bar", result[1].name);
  EXPECT_EQ(ast::PipelineStage::kCompute, result[1].stage);
}

TEST_F(InspectorGetEntryPointTest, MixFunctionsAndEntryPoints) {
  AddFunction("foo", ast::PipelineStage::kVertex);
  AddFunction("bar", ast::PipelineStage::kCompute);
  AddFunction("func", ast::PipelineStage::kNone);
  AddAncestorEntryPointToLastFunction("foo");
  AddAncestorEntryPointToLastFunction("bar");

  auto result = inspector()->GetEntryPoints();
  EXPECT_FALSE(inspector()->has_error());

  EXPECT_EQ(2u, result.size());
  EXPECT_EQ("foo", result[0].name);
  EXPECT_EQ(ast::PipelineStage::kVertex, result[0].stage);
  EXPECT_EQ("bar", result[1].name);
  EXPECT_EQ(ast::PipelineStage::kCompute, result[1].stage);
}

TEST_F(InspectorGetEntryPointTest, DefaultWorkgroupSize) {
  AddFunction("foo", ast::PipelineStage::kVertex);

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  ASSERT_EQ(1u, result.size());
  uint32_t x, y, z;
  std::tie(x, y, z) = result[0].workgroup_size();
  EXPECT_EQ(1u, x);
  EXPECT_EQ(1u, y);
  EXPECT_EQ(1u, z);
}

TEST_F(InspectorGetEntryPointTest, NonDefaultWorkgroupSize) {
  AddFunction("foo", ast::PipelineStage::kCompute);
  AddWorkGroupSizeToLastFunction(8u, 2u, 1u);
  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  ASSERT_EQ(1u, result.size());
  uint32_t x, y, z;
  std::tie(x, y, z) = result[0].workgroup_size();
  EXPECT_EQ(8u, x);
  EXPECT_EQ(2u, y);
  EXPECT_EQ(1u, z);
}

TEST_F(InspectorGetEntryPointTest, NoInOutVariables) {
  AddFunction("foo", ast::PipelineStage::kVertex);
  AddFunction("func", ast::PipelineStage::kNone);
  AddAncestorEntryPointToLastFunction("foo");

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  ASSERT_EQ(1u, result.size());

  EXPECT_EQ(0u, result[0].input_variables.size());
  EXPECT_EQ(0u, result[0].output_variables.size());
}

TEST_F(InspectorGetEntryPointTest, EntryPointInOutVariables) {
  ast::type::Type* type =
      ctx().type_mgr().Get(std::make_unique<ast::type::U32Type>());
  std::unique_ptr<ast::Variable> in =
      std::make_unique<ast::Variable>("in", ast::StorageClass::kInput, type);
  std::unique_ptr<ast::Variable> out =
      std::make_unique<ast::Variable>("out", ast::StorageClass::kOutput, type);

  AddFunction("foo", ast::PipelineStage::kVertex);
  AddReferencedVariableToLastFunction(in.get());
  AddReferencedVariableToLastFunction(out.get());
  AddFunction("func", ast::PipelineStage::kNone);
  AddAncestorEntryPointToLastFunction("foo");

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  ASSERT_EQ(1u, result.size());

  EXPECT_EQ(1u, result[0].input_variables.size());
  EXPECT_EQ("in", result[0].input_variables[0]);
  EXPECT_EQ(1u, result[0].output_variables.size());
  EXPECT_EQ("out", result[0].output_variables[0]);
}

TEST_F(InspectorGetEntryPointTest, FunctionInOutVariables) {
  ast::type::Type* type =
      ctx().type_mgr().Get(std::make_unique<ast::type::U32Type>());
  std::unique_ptr<ast::Variable> in =
      std::make_unique<ast::Variable>("in", ast::StorageClass::kInput, type);
  std::unique_ptr<ast::Variable> out =
      std::make_unique<ast::Variable>("out", ast::StorageClass::kOutput, type);

  AddFunction("foo", ast::PipelineStage::kVertex);
  AddFunction("func", ast::PipelineStage::kNone);
  AddReferencedVariableToLastFunction(in.get());
  AddReferencedVariableToLastFunction(out.get());
  AddAncestorEntryPointToLastFunction("foo");

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  ASSERT_EQ(1u, result.size());

  EXPECT_EQ(1u, result[0].input_variables.size());
  EXPECT_EQ("in", result[0].input_variables[0]);
  EXPECT_EQ(1u, result[0].output_variables.size());
  EXPECT_EQ("out", result[0].output_variables[0]);
}

TEST_F(InspectorGetEntryPointTest, SplitInOutVariables) {
  ast::type::Type* type =
      ctx().type_mgr().Get(std::make_unique<ast::type::U32Type>());
  std::unique_ptr<ast::Variable> in =
      std::make_unique<ast::Variable>("in", ast::StorageClass::kInput, type);
  std::unique_ptr<ast::Variable> out =
      std::make_unique<ast::Variable>("out", ast::StorageClass::kOutput, type);

  AddFunction("foo", ast::PipelineStage::kVertex);
  AddReferencedVariableToLastFunction(in.get());
  AddFunction("func", ast::PipelineStage::kNone);
  AddAncestorEntryPointToLastFunction("foo");
  AddReferencedVariableToLastFunction(out.get());

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  ASSERT_EQ(1u, result.size());

  EXPECT_EQ(1u, result[0].input_variables.size());
  EXPECT_EQ("in", result[0].input_variables[0]);
  EXPECT_EQ(1u, result[0].output_variables.size());
  EXPECT_EQ("out", result[0].output_variables[0]);
}

TEST_F(InspectorGetEntryPointTest, RepeatedInOutVariables) {
  ast::type::Type* type =
      ctx().type_mgr().Get(std::make_unique<ast::type::U32Type>());
  std::unique_ptr<ast::Variable> in =
      std::make_unique<ast::Variable>("in", ast::StorageClass::kInput, type);
  std::unique_ptr<ast::Variable> out =
      std::make_unique<ast::Variable>("out", ast::StorageClass::kOutput, type);

  AddFunction("foo", ast::PipelineStage::kVertex);
  AddReferencedVariableToLastFunction(in.get());
  AddReferencedVariableToLastFunction(out.get());
  AddFunction("func", ast::PipelineStage::kNone);
  AddReferencedVariableToLastFunction(in.get());
  AddReferencedVariableToLastFunction(out.get());

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  ASSERT_EQ(1u, result.size());

  EXPECT_EQ(1u, result[0].input_variables.size());
  EXPECT_EQ("in", result[0].input_variables[0]);
  EXPECT_EQ(1u, result[0].output_variables.size());
  EXPECT_EQ("out", result[0].output_variables[0]);
}

TEST_F(InspectorGetEntryPointTest, MultipleInOutVariables) {
  ast::type::Type* type =
      ctx().type_mgr().Get(std::make_unique<ast::type::U32Type>());
  std::unique_ptr<ast::Variable> in =
      std::make_unique<ast::Variable>("in", ast::StorageClass::kInput, type);
  std::unique_ptr<ast::Variable> in2 =
      std::make_unique<ast::Variable>("in2", ast::StorageClass::kInput, type);
  std::unique_ptr<ast::Variable> out =
      std::make_unique<ast::Variable>("out", ast::StorageClass::kOutput, type);
  std::unique_ptr<ast::Variable> out2 =
      std::make_unique<ast::Variable>("out2", ast::StorageClass::kOutput, type);

  AddFunction("foo", ast::PipelineStage::kVertex);
  AddReferencedVariableToLastFunction(in.get());
  AddReferencedVariableToLastFunction(out2.get());
  AddFunction("func", ast::PipelineStage::kNone);
  AddAncestorEntryPointToLastFunction("foo");
  AddReferencedVariableToLastFunction(in2.get());
  AddReferencedVariableToLastFunction(out.get());

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  ASSERT_EQ(1u, result.size());

  EXPECT_EQ(2u, result[0].input_variables.size());
  EXPECT_TRUE(ContainsString(result[0].input_variables, "in"));
  EXPECT_TRUE(ContainsString(result[0].input_variables, "in2"));
  EXPECT_EQ(2u, result[0].output_variables.size());
  EXPECT_TRUE(ContainsString(result[0].output_variables, "out"));
  EXPECT_TRUE(ContainsString(result[0].output_variables, "out2"));
}

TEST_F(InspectorGetEntryPointTest, MultipleEntryPointsInOutVariables) {
  ast::type::Type* type =
      ctx().type_mgr().Get(std::make_unique<ast::type::U32Type>());
  std::unique_ptr<ast::Variable> in =
      std::make_unique<ast::Variable>("in", ast::StorageClass::kInput, type);
  std::unique_ptr<ast::Variable> in2 =
      std::make_unique<ast::Variable>("in2", ast::StorageClass::kInput, type);
  std::unique_ptr<ast::Variable> out =
      std::make_unique<ast::Variable>("out", ast::StorageClass::kOutput, type);
  std::unique_ptr<ast::Variable> out2 =
      std::make_unique<ast::Variable>("out2", ast::StorageClass::kOutput, type);

  AddFunction("foo", ast::PipelineStage::kVertex);
  AddReferencedVariableToLastFunction(in.get());
  AddReferencedVariableToLastFunction(out2.get());
  AddFunction("bar", ast::PipelineStage::kFragment);
  AddReferencedVariableToLastFunction(in2.get());
  AddReferencedVariableToLastFunction(out.get());

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  ASSERT_EQ(2u, result.size());

  ASSERT_EQ("foo", result[0].name);
  EXPECT_EQ(1u, result[0].input_variables.size());
  EXPECT_EQ("in", result[0].input_variables[0]);
  EXPECT_EQ(1u, result[0].output_variables.size());
  EXPECT_EQ("out2", result[0].output_variables[0]);

  ASSERT_EQ("bar", result[1].name);
  EXPECT_EQ(1u, result[1].input_variables.size());
  EXPECT_EQ("in2", result[1].input_variables[0]);
  EXPECT_EQ(1u, result[1].output_variables.size());
  EXPECT_EQ("out", result[1].output_variables[0]);
}

TEST_F(InspectorGetEntryPointTest, MultipleEntryPointsSharedInOutVariables) {
  ast::type::Type* type =
      ctx().type_mgr().Get(std::make_unique<ast::type::U32Type>());
  std::unique_ptr<ast::Variable> in =
      std::make_unique<ast::Variable>("in", ast::StorageClass::kInput, type);
  std::unique_ptr<ast::Variable> in2 =
      std::make_unique<ast::Variable>("in2", ast::StorageClass::kInput, type);
  std::unique_ptr<ast::Variable> out =
      std::make_unique<ast::Variable>("out", ast::StorageClass::kOutput, type);
  std::unique_ptr<ast::Variable> out2 =
      std::make_unique<ast::Variable>("out2", ast::StorageClass::kOutput, type);

  AddFunction("foo", ast::PipelineStage::kVertex);
  AddReferencedVariableToLastFunction(in.get());
  AddReferencedVariableToLastFunction(out.get());
  AddFunction("bar", ast::PipelineStage::kFragment);
  AddFunction("func", ast::PipelineStage::kNone);
  AddAncestorEntryPointToLastFunction("foo");
  AddAncestorEntryPointToLastFunction("bar");
  AddReferencedVariableToLastFunction(in2.get());
  AddReferencedVariableToLastFunction(out2.get());

  auto result = inspector()->GetEntryPoints();
  ASSERT_FALSE(inspector()->has_error());

  ASSERT_EQ(2u, result.size());

  ASSERT_EQ("foo", result[0].name);
  EXPECT_EQ(2u, result[0].input_variables.size());
  EXPECT_TRUE(ContainsString(result[0].input_variables, "in"));
  EXPECT_TRUE(ContainsString(result[0].input_variables, "in2"));
  EXPECT_EQ(2u, result[0].output_variables.size());
  EXPECT_TRUE(ContainsString(result[0].output_variables, "out"));
  EXPECT_TRUE(ContainsString(result[0].output_variables, "out2"));

  ASSERT_EQ("bar", result[1].name);
  EXPECT_EQ(1u, result[1].input_variables.size());
  EXPECT_EQ("in2", result[1].input_variables[0]);
  EXPECT_EQ(1u, result[1].output_variables.size());
  EXPECT_EQ("out2", result[1].output_variables[0]);
}

}  // namespace
}  // namespace inspector
}  // namespace tint
