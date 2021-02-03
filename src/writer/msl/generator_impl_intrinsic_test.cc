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

#include <sstream>

#include "gtest/gtest.h"
#include "src/ast/call_expression.h"
#include "src/ast/identifier_expression.h"
#include "src/program.h"
#include "src/semantic/call.h"
#include "src/type/f32_type.h"
#include "src/type/vector_type.h"
#include "src/type_determiner.h"
#include "src/writer/msl/generator_impl.h"
#include "src/writer/msl/test_helper.h"

namespace tint {
namespace writer {
namespace msl {
namespace {

using MslGeneratorImplTest = TestHelper;

enum class ParamType {
  kF32,
  kU32,
  kBool,
};

struct IntrinsicData {
  semantic::IntrinsicType intrinsic;
  ParamType type;
  const char* msl_name;
};
inline std::ostream& operator<<(std::ostream& out, IntrinsicData data) {
  out << data.msl_name << "<";
  switch (data.type) {
    case ParamType::kF32:
      out << "f32";
      break;
    case ParamType::kU32:
      out << "u32";
      break;
    case ParamType::kBool:
      out << "bool";
      break;
  }
  out << ">";
  return out;
}

ast::CallExpression* GenerateCall(semantic::IntrinsicType intrinsic,
                                  ParamType type,
                                  ProgramBuilder* builder) {
  std::string name;
  std::ostringstream str(name);
  str << intrinsic;
  switch (intrinsic) {
    case semantic::IntrinsicType::kAcos:
    case semantic::IntrinsicType::kAsin:
    case semantic::IntrinsicType::kAtan:
    case semantic::IntrinsicType::kCeil:
    case semantic::IntrinsicType::kCos:
    case semantic::IntrinsicType::kCosh:
    case semantic::IntrinsicType::kDpdx:
    case semantic::IntrinsicType::kDpdxCoarse:
    case semantic::IntrinsicType::kDpdxFine:
    case semantic::IntrinsicType::kDpdy:
    case semantic::IntrinsicType::kDpdyCoarse:
    case semantic::IntrinsicType::kDpdyFine:
    case semantic::IntrinsicType::kExp:
    case semantic::IntrinsicType::kExp2:
    case semantic::IntrinsicType::kFloor:
    case semantic::IntrinsicType::kFract:
    case semantic::IntrinsicType::kFwidth:
    case semantic::IntrinsicType::kFwidthCoarse:
    case semantic::IntrinsicType::kFwidthFine:
    case semantic::IntrinsicType::kInverseSqrt:
    case semantic::IntrinsicType::kIsFinite:
    case semantic::IntrinsicType::kIsInf:
    case semantic::IntrinsicType::kIsNan:
    case semantic::IntrinsicType::kIsNormal:
    case semantic::IntrinsicType::kLdexp:
    case semantic::IntrinsicType::kLength:
    case semantic::IntrinsicType::kLog:
    case semantic::IntrinsicType::kLog2:
    case semantic::IntrinsicType::kNormalize:
    case semantic::IntrinsicType::kReflect:
    case semantic::IntrinsicType::kRound:
    case semantic::IntrinsicType::kSin:
    case semantic::IntrinsicType::kSinh:
    case semantic::IntrinsicType::kSqrt:
    case semantic::IntrinsicType::kTan:
    case semantic::IntrinsicType::kTanh:
    case semantic::IntrinsicType::kTrunc:
    case semantic::IntrinsicType::kSign:
      return builder->Call(str.str(), "f1");
    case semantic::IntrinsicType::kAtan2:
    case semantic::IntrinsicType::kCross:
    case semantic::IntrinsicType::kDot:
    case semantic::IntrinsicType::kDistance:
    case semantic::IntrinsicType::kPow:
    case semantic::IntrinsicType::kStep:
      return builder->Call(str.str(), "f1", "f2");
    case semantic::IntrinsicType::kFma:
    case semantic::IntrinsicType::kMix:
    case semantic::IntrinsicType::kFaceForward:
    case semantic::IntrinsicType::kSmoothStep:
      return builder->Call(str.str(), "f1", "f2", "f3");
    case semantic::IntrinsicType::kAll:
    case semantic::IntrinsicType::kAny:
      return builder->Call(str.str(), "b1");
    case semantic::IntrinsicType::kAbs:
      if (type == ParamType::kF32) {
        return builder->Call(str.str(), "f1");
      } else {
        return builder->Call(str.str(), "u1");
      }
    case semantic::IntrinsicType::kCountOneBits:
    case semantic::IntrinsicType::kReverseBits:
      return builder->Call(str.str(), "u1");
    case semantic::IntrinsicType::kMax:
    case semantic::IntrinsicType::kMin:
      if (type == ParamType::kF32) {
        return builder->Call(str.str(), "f1", "f2");
      } else {
        return builder->Call(str.str(), "u1", "u2");
      }
    case semantic::IntrinsicType::kClamp:
      if (type == ParamType::kF32) {
        return builder->Call(str.str(), "f1", "f2", "f3");
      } else {
        return builder->Call(str.str(), "u1", "u2", "u3");
      }
    case semantic::IntrinsicType::kSelect:
      return builder->Call(str.str(), "f1", "f2", "b1");
    case semantic::IntrinsicType::kDeterminant:
      return builder->Call(str.str(), "m1");
    default:
      break;
  }
  return nullptr;
}

using MslIntrinsicTest = TestParamHelper<IntrinsicData>;
TEST_P(MslIntrinsicTest, Emit) {
  auto param = GetParam();

  auto* call = GenerateCall(param.intrinsic, param.type, this);
  ASSERT_NE(nullptr, call) << "Unhandled intrinsic";
  WrapInFunction(call);

  Global("f1", ast::StorageClass::kFunction, ty.vec2<float>());
  Global("f2", ast::StorageClass::kFunction, ty.vec2<float>());
  Global("f3", ast::StorageClass::kFunction, ty.vec2<float>());
  Global("u1", ast::StorageClass::kFunction, ty.vec2<unsigned int>());
  Global("u2", ast::StorageClass::kFunction, ty.vec2<unsigned int>());
  Global("u3", ast::StorageClass::kFunction, ty.vec2<unsigned int>());
  Global("b1", ast::StorageClass::kFunction, ty.vec2<bool>());
  Global("m1", ast::StorageClass::kFunction, ty.mat2x2<float>());

  GeneratorImpl& gen = Build();

  auto* sem = program->Sem().Get(call);
  ASSERT_NE(sem, nullptr);
  auto* target = call->As<semantic::CallTarget>();
  ASSERT_NE(target, nullptr);
  auto* intrinsic = target->As<semantic::Intrinsic>();
  ASSERT_NE(intrinsic, nullptr);

  EXPECT_EQ(gen.generate_builtin_name(intrinsic), param.msl_name);
}
INSTANTIATE_TEST_SUITE_P(
    MslGeneratorImplTest,
    MslIntrinsicTest,
    testing::Values(IntrinsicData{semantic::IntrinsicType::kAbs,
                                  ParamType::kF32, "metal::fabs"},
                    IntrinsicData{semantic::IntrinsicType::kAbs,
                                  ParamType::kU32, "metal::abs"},
                    IntrinsicData{semantic::IntrinsicType::kAcos,
                                  ParamType::kF32, "metal::acos"},
                    IntrinsicData{semantic::IntrinsicType::kAll,
                                  ParamType::kBool, "metal::all"},
                    IntrinsicData{semantic::IntrinsicType::kAny,
                                  ParamType::kBool, "metal::any"},
                    IntrinsicData{semantic::IntrinsicType::kAsin,
                                  ParamType::kF32, "metal::asin"},
                    IntrinsicData{semantic::IntrinsicType::kAtan,
                                  ParamType::kF32, "metal::atan"},
                    IntrinsicData{semantic::IntrinsicType::kAtan2,
                                  ParamType::kF32, "metal::atan2"},
                    IntrinsicData{semantic::IntrinsicType::kCeil,
                                  ParamType::kF32, "metal::ceil"},
                    IntrinsicData{semantic::IntrinsicType::kClamp,
                                  ParamType::kF32, "metal::clamp"},
                    IntrinsicData{semantic::IntrinsicType::kClamp,
                                  ParamType::kU32, "metal::clamp"},
                    IntrinsicData{semantic::IntrinsicType::kCos,
                                  ParamType::kF32, "metal::cos"},
                    IntrinsicData{semantic::IntrinsicType::kCosh,
                                  ParamType::kF32, "metal::cosh"},
                    IntrinsicData{semantic::IntrinsicType::kCountOneBits,
                                  ParamType::kU32, "metal::popcount"},
                    IntrinsicData{semantic::IntrinsicType::kCross,
                                  ParamType::kF32, "metal::cross"},
                    IntrinsicData{semantic::IntrinsicType::kDeterminant,
                                  ParamType::kF32, "metal::determinant"},
                    IntrinsicData{semantic::IntrinsicType::kDistance,
                                  ParamType::kF32, "metal::distance"},
                    IntrinsicData{semantic::IntrinsicType::kDot,
                                  ParamType::kF32, "metal::dot"},
                    IntrinsicData{semantic::IntrinsicType::kDpdx,
                                  ParamType::kF32, "metal::dfdx"},
                    IntrinsicData{semantic::IntrinsicType::kDpdxCoarse,
                                  ParamType::kF32, "metal::dfdx"},
                    IntrinsicData{semantic::IntrinsicType::kDpdxFine,
                                  ParamType::kF32, "metal::dfdx"},
                    IntrinsicData{semantic::IntrinsicType::kDpdy,
                                  ParamType::kF32, "metal::dfdy"},
                    IntrinsicData{semantic::IntrinsicType::kDpdyCoarse,
                                  ParamType::kF32, "metal::dfdy"},
                    IntrinsicData{semantic::IntrinsicType::kDpdyFine,
                                  ParamType::kF32, "metal::dfdy"},
                    IntrinsicData{semantic::IntrinsicType::kExp,
                                  ParamType::kF32, "metal::exp"},
                    IntrinsicData{semantic::IntrinsicType::kExp2,
                                  ParamType::kF32, "metal::exp2"},
                    IntrinsicData{semantic::IntrinsicType::kFaceForward,
                                  ParamType::kF32, "metal::faceforward"},
                    IntrinsicData{semantic::IntrinsicType::kFloor,
                                  ParamType::kF32, "metal::floor"},
                    IntrinsicData{semantic::IntrinsicType::kFma,
                                  ParamType::kF32, "metal::fma"},
                    IntrinsicData{semantic::IntrinsicType::kFract,
                                  ParamType::kF32, "metal::fract"},
                    IntrinsicData{semantic::IntrinsicType::kFwidth,
                                  ParamType::kF32, "metal::fwidth"},
                    IntrinsicData{semantic::IntrinsicType::kFwidthCoarse,
                                  ParamType::kF32, "metal::fwidth"},
                    IntrinsicData{semantic::IntrinsicType::kFwidthFine,
                                  ParamType::kF32, "metal::fwidth"},
                    IntrinsicData{semantic::IntrinsicType::kInverseSqrt,
                                  ParamType::kF32, "metal::rsqrt"},
                    IntrinsicData{semantic::IntrinsicType::kIsFinite,
                                  ParamType::kF32, "metal::isfinite"},
                    IntrinsicData{semantic::IntrinsicType::kIsInf,
                                  ParamType::kF32, "metal::isinf"},
                    IntrinsicData{semantic::IntrinsicType::kIsNan,
                                  ParamType::kF32, "metal::isnan"},
                    IntrinsicData{semantic::IntrinsicType::kIsNormal,
                                  ParamType::kF32, "metal::isnormal"},
                    IntrinsicData{semantic::IntrinsicType::kLdexp,
                                  ParamType::kF32, "metal::ldexp"},
                    IntrinsicData{semantic::IntrinsicType::kLength,
                                  ParamType::kF32, "metal::length"},
                    IntrinsicData{semantic::IntrinsicType::kLog,
                                  ParamType::kF32, "metal::log"},
                    IntrinsicData{semantic::IntrinsicType::kLog2,
                                  ParamType::kF32, "metal::log2"},
                    IntrinsicData{semantic::IntrinsicType::kMax,
                                  ParamType::kF32, "metal::fmax"},
                    IntrinsicData{semantic::IntrinsicType::kMax,
                                  ParamType::kU32, "metal::max"},
                    IntrinsicData{semantic::IntrinsicType::kMin,
                                  ParamType::kF32, "metal::fmin"},
                    IntrinsicData{semantic::IntrinsicType::kMin,
                                  ParamType::kU32, "metal::min"},
                    IntrinsicData{semantic::IntrinsicType::kNormalize,
                                  ParamType::kF32, "metal::normalize"},
                    IntrinsicData{semantic::IntrinsicType::kPow,
                                  ParamType::kF32, "metal::pow"},
                    IntrinsicData{semantic::IntrinsicType::kReflect,
                                  ParamType::kF32, "metal::reflect"},
                    IntrinsicData{semantic::IntrinsicType::kReverseBits,
                                  ParamType::kU32, "metal::reverse_bits"},
                    IntrinsicData{semantic::IntrinsicType::kRound,
                                  ParamType::kU32, "metal::round"},
                    IntrinsicData{semantic::IntrinsicType::kSelect,
                                  ParamType::kF32, "metal::select"},
                    IntrinsicData{semantic::IntrinsicType::kSign,
                                  ParamType::kF32, "metal::sign"},
                    IntrinsicData{semantic::IntrinsicType::kSin,
                                  ParamType::kF32, "metal::sin"},
                    IntrinsicData{semantic::IntrinsicType::kSinh,
                                  ParamType::kF32, "metal::sinh"},
                    IntrinsicData{semantic::IntrinsicType::kSmoothStep,
                                  ParamType::kF32, "metal::smoothstep"},
                    IntrinsicData{semantic::IntrinsicType::kSqrt,
                                  ParamType::kF32, "metal::sqrt"},
                    IntrinsicData{semantic::IntrinsicType::kStep,
                                  ParamType::kF32, "metal::step"},
                    IntrinsicData{semantic::IntrinsicType::kTan,
                                  ParamType::kF32, "metal::tan"},
                    IntrinsicData{semantic::IntrinsicType::kTanh,
                                  ParamType::kF32, "metal::tanh"},
                    IntrinsicData{semantic::IntrinsicType::kTrunc,
                                  ParamType::kF32, "metal::trunc"}));

TEST_F(MslGeneratorImplTest, Intrinsic_Call) {
  Global("param1", ast::StorageClass::kFunction, ty.vec2<f32>());
  Global("param2", ast::StorageClass::kFunction, ty.vec2<f32>());

  auto* call = Call("dot", "param1", "param2");
  WrapInFunction(call);

  GeneratorImpl& gen = Build();

  gen.increment_indent();
  ASSERT_TRUE(gen.EmitExpression(call)) << gen.error();
  EXPECT_EQ(gen.result(), "  metal::dot(param1, param2)");
}

}  // namespace
}  // namespace msl
}  // namespace writer
}  // namespace tint
