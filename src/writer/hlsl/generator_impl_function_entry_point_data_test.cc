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

#include <unordered_set>

#include "src/ast/assignment_statement.h"
#include "src/ast/location_decoration.h"
#include "src/ast/member_accessor_expression.h"
#include "src/ast/pipeline_stage.h"
#include "src/ast/stage_decoration.h"
#include "src/ast/type/vector_type.h"
#include "src/writer/hlsl/test_helper.h"

namespace tint {
namespace writer {
namespace hlsl {
namespace {

using HlslGeneratorImplTest_EntryPoint = TestHelper;

TEST_F(HlslGeneratorImplTest_EntryPoint,
       Emit_Function_EntryPointData_Vertex_Input) {
  // [[location 0]] var<in> foo : f32;
  // [[location 1]] var<in> bar : i32;
  //
  // struct vtx_main_in {
  //   float foo : TEXCOORD0;
  //   int bar : TEXCOORD1;
  // };

  auto foo_var = make_decorated_var("foo", ast::StorageClass::kInput, &f32);
  set_location(foo_var.get(), 0);

  auto bar_var = make_decorated_var("bar", ast::StorageClass::kInput, &i32);
  set_location(bar_var.get(), 1);

  mod.AddGlobalVariable(std::move(foo_var));
  mod.AddGlobalVariable(std::move(bar_var));

  ast::VariableList params;
  auto func = make_func("vtx_main", &f32);
  set_pipeline_stage(func, ast::PipelineStage::kVertex);

  auto body = make_block(std::make_unique<ast::AssignmentStatement>(
                             make_expr("foo"), make_expr("foo")),
                         std::make_unique<ast::AssignmentStatement>(
                             make_expr("bar"), make_expr("bar")));
  func->set_body(std::move(body));

  std::unordered_set<std::string> globals;

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(gen.EmitEntryPointData(out, func, globals)) << gen.error();
  EXPECT_EQ(result(), R"(struct tint_7674785f6d61696e5f696e {
  float tint_666f6f : TEXCOORD0;
  int tint_626172 : TEXCOORD1;
};

)");
}

TEST_F(HlslGeneratorImplTest_EntryPoint,
       Emit_Function_EntryPointData_Vertex_Output) {
  // [[location 0]] var<out> foo : f32;
  // [[location 1]] var<out> bar : i32;
  //
  // struct vtx_main_out {
  //   float foo : TEXCOORD0;
  //   int bar : TEXCOORD1;
  // };

  auto foo_var = make_decorated_var("foo", ast::StorageClass::kOutput, &f32);
  set_location(foo_var.get(), 0);

  auto bar_var = make_decorated_var("bar", ast::StorageClass::kOutput, &i32);
  set_location(bar_var.get(), 1);

  mod.AddGlobalVariable(std::move(foo_var));
  mod.AddGlobalVariable(std::move(bar_var));

  auto func = make_func("vtx_main", &f32);
  set_pipeline_stage(func, ast::PipelineStage::kVertex);

  auto body = make_block(std::make_unique<ast::AssignmentStatement>(
                             make_expr("foo"), make_expr("foo")),
                         std::make_unique<ast::AssignmentStatement>(
                             make_expr("bar"), make_expr("bar")));
  func->set_body(std::move(body));

  std::unordered_set<std::string> globals;

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(gen.EmitEntryPointData(out, func, globals)) << gen.error();
  EXPECT_EQ(result(), R"(struct tint_7674785f6d61696e5f6f7574 {
  float tint_666f6f : TEXCOORD0;
  int tint_626172 : TEXCOORD1;
};

)");
}

TEST_F(HlslGeneratorImplTest_EntryPoint,
       Emit_Function_EntryPointData_Fragment_Input) {
  // [[location 0]] var<in> foo : f32;
  // [[location 1]] var<in> bar : i32;
  //
  // struct frag_main_in {
  //   float foo : TEXCOORD0;
  //   int bar : TEXCOORD1;
  // };

  auto foo_var = make_decorated_var("foo", ast::StorageClass::kInput, &f32);
  set_location(foo_var.get(), 0);

  auto bar_var = make_decorated_var("bar", ast::StorageClass::kInput, &i32);
  set_location(bar_var.get(), 1);

  mod.AddGlobalVariable(std::move(foo_var));
  mod.AddGlobalVariable(std::move(bar_var));

  auto func = make_func("main", &f32);
  set_pipeline_stage(func, ast::PipelineStage::kVertex);

  auto body = make_block(std::make_unique<ast::AssignmentStatement>(
                             make_expr("foo"), make_expr("foo")),
                         std::make_unique<ast::AssignmentStatement>(
                             make_expr("bar"), make_expr("bar")));
  func->set_body(std::move(body));

  std::unordered_set<std::string> globals;

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(gen.EmitEntryPointData(out, func, globals)) << gen.error();
  EXPECT_EQ(result(), R"(struct tint_6d61696e5f696e {
  float tint_666f6f : TEXCOORD0;
  int tint_626172 : TEXCOORD1;
};

)");
}

TEST_F(HlslGeneratorImplTest_EntryPoint,
       Emit_Function_EntryPointData_Fragment_Output) {
  // [[location 0]] var<out> foo : f32;
  // [[location 1]] var<out> bar : i32;
  //
  // struct frag_main_out {
  //   float foo : SV_Target0;
  //   int bar : SV_Target1;
  // };

  auto foo_var = make_decorated_var("foo", ast::StorageClass::kOutput, &f32);
  set_location(foo_var.get(), 0);

  auto bar_var = make_decorated_var("bar", ast::StorageClass::kOutput, &i32);
  set_location(bar_var.get(), 1);

  mod.AddGlobalVariable(std::move(foo_var));
  mod.AddGlobalVariable(std::move(bar_var));

  auto func = make_func("main", &f32);
  set_pipeline_stage(func, ast::PipelineStage::kFragment);

  auto body = make_block(std::make_unique<ast::AssignmentStatement>(
                             make_expr("foo"), make_expr("foo")),
                         std::make_unique<ast::AssignmentStatement>(
                             make_expr("bar"), make_expr("bar")));
  func->set_body(std::move(body));

  std::unordered_set<std::string> globals;

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(gen.EmitEntryPointData(out, func, globals)) << gen.error();
  EXPECT_EQ(result(), R"(struct tint_6d61696e5f6f7574 {
  float tint_666f6f : SV_Target0;
  int tint_626172 : SV_Target1;
};

)");
}

TEST_F(HlslGeneratorImplTest_EntryPoint,
       Emit_Function_EntryPointData_Compute_Input) {
  // [[location 0]] var<in> foo : f32;
  // [[location 1]] var<in> bar : i32;
  //
  // -> Error, not allowed

  auto foo_var = make_decorated_var("foo", ast::StorageClass::kInput, &f32);
  set_location(foo_var.get(), 0);

  auto bar_var = make_decorated_var("bar", ast::StorageClass::kInput, &i32);
  set_location(bar_var.get(), 1);

  mod.AddGlobalVariable(std::move(foo_var));
  mod.AddGlobalVariable(std::move(bar_var));

  auto func = make_func("main", &f32);
  set_pipeline_stage(func, ast::PipelineStage::kCompute);

  auto body = make_block(std::make_unique<ast::AssignmentStatement>(
                             make_expr("foo"), make_expr("foo")),
                         std::make_unique<ast::AssignmentStatement>(
                             make_expr("bar"), make_expr("bar")));
  func->set_body(std::move(body));

  std::unordered_set<std::string> globals;

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_FALSE(gen.EmitEntryPointData(out, func, globals)) << gen.error();
  EXPECT_EQ(gen.error(), R"(invalid location variable for pipeline stage)");
}

TEST_F(HlslGeneratorImplTest_EntryPoint,
       Emit_Function_EntryPointData_Compute_Output) {
  // [[location 0]] var<out> foo : f32;
  // [[location 1]] var<out> bar : i32;
  //
  // -> Error not allowed

  auto foo_var = make_decorated_var("foo", ast::StorageClass::kOutput, &f32);
  set_location(foo_var.get(), 0);

  auto bar_var = make_decorated_var("bar", ast::StorageClass::kOutput, &i32);
  set_location(bar_var.get(), 1);

  mod.AddGlobalVariable(std::move(foo_var));
  mod.AddGlobalVariable(std::move(bar_var));

  auto func = make_func("main", &f32);
  set_pipeline_stage(func, ast::PipelineStage::kCompute);

  auto body = make_block(std::make_unique<ast::AssignmentStatement>(
                             make_expr("foo"), make_expr("foo")),
                         std::make_unique<ast::AssignmentStatement>(
                             make_expr("bar"), make_expr("bar")));
  func->set_body(std::move(body));

  std::unordered_set<std::string> globals;

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_FALSE(gen.EmitEntryPointData(out, func, globals)) << gen.error();
  EXPECT_EQ(gen.error(), R"(invalid location variable for pipeline stage)");
}

TEST_F(HlslGeneratorImplTest_EntryPoint,
       Emit_Function_EntryPointData_Builtins) {
  // [[builtin frag_coord]] var<in> coord : vec4<f32>;
  // [[builtin frag_depth]] var<out> depth : f32;
  //
  // struct main_in {
  //   vector<float, 4> coord : SV_Position;
  // };
  //
  // struct main_out {
  //   float depth : SV_Depth;
  // };

  ast::type::VectorType vec4(&f32, 4);

  auto coord_var =
      make_decorated_var("coord", ast::StorageClass::kInput, &vec4);
  set_builtin(coord_var.get(), ast::Builtin::kFragCoord);

  auto depth_var =
      make_decorated_var("depth", ast::StorageClass::kOutput, &f32);
  set_builtin(depth_var.get(), ast::Builtin::kFragDepth);

  mod.AddGlobalVariable(std::move(coord_var));
  mod.AddGlobalVariable(std::move(depth_var));

  auto func = make_func("main", &void_type);
  set_pipeline_stage(func, ast::PipelineStage::kFragment);

  auto body = make_block(std::make_unique<ast::AssignmentStatement>(
      make_expr("depth"), std::make_unique<ast::MemberAccessorExpression>(
                              make_expr("coord"), make_expr("x"))));
  func->set_body(std::move(body));

  std::unordered_set<std::string> globals;

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(gen.EmitEntryPointData(out, func, globals)) << gen.error();
  EXPECT_EQ(result(), R"(struct tint_6d61696e5f696e {
  vector<float, 4> tint_636f6f7264 : SV_Position;
};

struct tint_6d61696e5f6f7574 {
  float tint_6465707468 : SV_Depth;
};

)");
}

}  // namespace
}  // namespace hlsl
}  // namespace writer
}  // namespace tint
