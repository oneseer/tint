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

#include "src/ast/transform/vertex_pulling_transform.h"

#include "gtest/gtest.h"
#include "src/ast/type/void_type.h"

namespace tint {
namespace ast {
namespace transform {
namespace {

class VertexPullingTransformHelper {
 public:
  VertexPullingTransformHelper()
      : transform_(std::make_unique<VertexPullingTransform>(&ctx_, &mod_)) {}

  void InitEmpty() {
    transform()->SetVertexState(&vertex_state_);
    auto ep = std::make_unique<ast::EntryPoint>(ast::PipelineStage::kVertex,
                                                "ep", "vtx_main");
    mod()->AddEntryPoint(std::move(ep));

    ast::type::VoidType void_type;
    ast::VariableList params;
    auto func = std::make_unique<ast::Function>("vtx_main", std::move(params),
                                                &void_type);
    mod()->AddFunction(std::move(func));
  }

  VertexPullingTransform* transform() { return transform_.get(); }

  ast::Module* mod() { return &mod_; }

 private:
  Context ctx_;
  ast::Module mod_;
  std::unique_ptr<VertexPullingTransform> transform_;

  VertexStateDescriptor vertex_state_ = {};
};

class VertexPullingTransformTest : public VertexPullingTransformHelper,
                                   public testing::Test {};

template <typename T>
class VertexPullingTransformTestWithParam : public VertexPullingTransformHelper,
                                            public testing::TestWithParam<T> {};

TEST_F(VertexPullingTransformTest, Error_NoVertexState) {
  EXPECT_FALSE(transform()->Run());
  EXPECT_EQ(transform()->Error(), "SetVertexState not called");
}

TEST_F(VertexPullingTransformTest, Error_NoEntryPoint) {
  VertexStateDescriptor d = {};
  transform()->SetVertexState(&d);
  EXPECT_FALSE(transform()->Run());
  EXPECT_EQ(transform()->Error(), "Vertex stage entry point not found");
}

TEST_F(VertexPullingTransformTest, Error_NoMatchingFunction) {
  VertexStateDescriptor d = {};
  transform()->SetVertexState(&d);
  auto ep = std::make_unique<ast::EntryPoint>(ast::PipelineStage::kVertex, "ep",
                                              "vtx_main");
  mod()->AddEntryPoint(std::move(ep));
  EXPECT_FALSE(transform()->Run());
  EXPECT_EQ(transform()->Error(),
            "Vertex function matching entry point not found");
}

TEST_F(VertexPullingTransformTest, EmptyModule) {
  InitEmpty();
  EXPECT_TRUE(transform()->Run());
}

}  // namespace
}  // namespace transform
}  // namespace ast
}  // namespace tint
