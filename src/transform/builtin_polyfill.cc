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

#include "src/transform/builtin_polyfill.h"

#include "src/program_builder.h"
#include "src/sem/builtin.h"
#include "src/sem/call.h"
#include "src/utils/map.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::BuiltinPolyfill);
TINT_INSTANTIATE_TYPEINFO(tint::transform::BuiltinPolyfill::Config);

namespace tint {
namespace transform {

BuiltinPolyfill::BuiltinPolyfill() = default;

BuiltinPolyfill::~BuiltinPolyfill() = default;

bool BuiltinPolyfill::ShouldRun(const Program* program,
                                const DataMap& data) const {
  if (auto* cfg = data.Get<Config>()) {
    auto builtins = cfg->builtins;
    auto& sem = program->Sem();
    for (auto* node : program->ASTNodes().Objects()) {
      if (auto* call = sem.Get<sem::Call>(node)) {
        if (auto* builtin = call->Target()->As<sem::Builtin>()) {
          switch (builtin->Type()) {
            case sem::BuiltinType::kCountLeadingZeros:
              if (builtins.count_leading_zeros) {
                return true;
              }
              break;
            default:
              break;
          }
        }
      }
    }
  }
  return false;
}

void BuiltinPolyfill::Run(CloneContext& ctx,
                          const DataMap& data,
                          DataMap&) const {
  if (auto* cfg = data.Get<Config>()) {
    std::unordered_map<const sem::Builtin*, Symbol> polyfills;

    ctx.ReplaceAll([&](const ast::CallExpression* expr)
                       -> const ast::CallExpression* {
      auto builtins = cfg->builtins;
      auto& sem = ctx.src->Sem();
      auto& b = *ctx.dst;
      if (auto* call = sem.Get<sem::Call>(expr)) {
        if (auto* builtin = call->Target()->As<sem::Builtin>()) {
          switch (builtin->Type()) {
            case sem::BuiltinType::kCountLeadingZeros:
              if (builtins.count_leading_zeros) {
                auto polyfill = utils::GetOrCreate(polyfills, builtin, [&] {
                  auto name = b.Symbols().New("tint_count_leading_zeros");
                  uint32_t width = 1;
                  if (auto* v =
                          builtin->Parameters()[0]->Type()->As<sem::Vector>()) {
                    width = v->Width();
                  }

                  auto P = [&]() {
                    return CreateASTTypeFor(ctx,
                                            builtin->Parameters()[0]->Type());
                  };
                  auto R = [&]() {
                    return CreateASTTypeFor(ctx, builtin->ReturnType());
                  };
                  // Returns either u32 or vecN<u32>
                  auto U = [&]() -> const ast::Type* {
                    if (width == 1) {
                      return b.ty.u32();
                    }
                    return b.ty.vec<ProgramBuilder::u32>(width);
                  };
                  auto V = [&](uint32_t value) -> const ast::Expression* {
                    if (width == 1) {
                      return b.Expr(value);
                    }
                    return b.Construct(b.ty.vec<ProgramBuilder::u32>(width),
                                       value);
                  };
                  b.Func(
                      name, {b.Param("v", P())}, R(),
                      {
                          // https://en.wikipedia.org/wiki/Find_first_set#CLZ
                          //  r = (x > 0xffff) << 4; x >>= r;
                          //  q = (x > 0xff  ) << 3; x >>= q; r |= q;
                          //  q = (x > 0xf   ) << 2; x >>= q; r |= q;
                          //  q = (x > 0x3   ) << 1; x >>= q; r |= q;
                          //                                  r |= (x >> 1);

                          // var x = T(in);
                          b.Decl(b.Var("x", nullptr,
                                       b.Construct(U(), b.Expr("v")))),
                          // var r = select(T(0), T(16), x > T(0xffff));
                          b.Decl(b.Var("r", nullptr,
                                       b.Call("select", V(0), V(16),
                                              b.GreaterThan("x", V(0xffff))))),
                          // x = x >> r;
                          b.Assign("x", b.Shr("x", "r")),
                          // var q = select(T(0), T(8), x > T(0xff));
                          b.Decl(b.Var("q", nullptr,
                                       b.Call("select", V(0), V(8),
                                              b.GreaterThan("x", V(0xff))))),
                          // x = x >> q;
                          b.Assign("x", b.Shr("x", "q")),
                          // r = r | q;
                          b.Assign("r", b.Or("r", "q")),
                          // q = select(T(0), T(4), x > T(0xf));
                          b.Assign("q", b.Call("select", V(0), V(4),
                                               b.GreaterThan("x", V(0xf)))),
                          // x = x >> q;
                          b.Assign("x", b.Shr("x", "q")),
                          // r = r | q;
                          b.Assign("r", b.Or("r", "q")),
                          // q = select(T(0), T(2), x > T(0x3));
                          b.Assign("q", b.Call("select", V(0), V(2),
                                               b.GreaterThan("x", V(0x3)))),
                          // x = x >> q;
                          b.Assign("x", b.Shr("x", "q")),
                          // r = r | q;
                          b.Assign("r", b.Or("r", "q")),
                          // r = x >> 1;
                          b.Assign("r", b.Shr("x", V(1))),
                          // return R(r);
                          b.Return(b.Construct(R(), "r")),
                      });
                  return name;
                });
                return b.Call(polyfill, ctx.Clone(call->Declaration()->args));
              }
              break;
            default:
              break;
          }
        }
      }
      return nullptr;
    });
  }
  ctx.Clone();
}

BuiltinPolyfill::Config::Config(const Builtins& b) : builtins(b) {}
BuiltinPolyfill::Config::Config(const Config&) = default;
BuiltinPolyfill::Config::~Config() = default;

}  // namespace transform
}  // namespace tint
