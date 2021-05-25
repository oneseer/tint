// Builder for 'bool' types
class bool_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_bool(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_bool(state);
  }
  std::string str() const override {
    return "bool";
  }
};

// Builder for 'f32' types
class f32_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_f32(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_f32(state);
  }
  std::string str() const override {
    return "f32";
  }
};

// Builder for 'i32' types
class i32_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_i32(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_i32(state);
  }
  std::string str() const override {
    return "i32";
  }
};

// Builder for 'u32' types
class u32_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_u32(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_u32(state);
  }
  std::string str() const override {
    return "u32";
  }
};

// Builder for 'vec2' types
class vec2_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_vec2(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_vec2(state, T);
  }
  std::string str() const override {
    return "vec2<T>";
  }
};

// Builder for 'vec3' types
class vec3_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_vec3(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_vec3(state, T);
  }
  std::string str() const override {
    return "vec3<T>";
  }
};

// Builder for 'vec4' types
class vec4_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_vec4(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_vec4(state, T);
  }
  std::string str() const override {
    return "vec4<T>";
  }
};

// Builder for 'vec' types
class vec_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    uint32_t N = 0;
    const sem::Type* T = nullptr;
    if (!match_vec(ty, N, T)) {
      return false;
    }
    return state.CloseNumber(N) && state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    uint32_t N = state.ClosedNumber(0);
    const sem::Type* T = state.ClosedType(1);
    return build_vec(state, N, T);
  }
  std::string str() const override {
    return "vec<N, T>";
  }
};

// Builder for 'mat' types
class mat_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    uint32_t N = 0;
    uint32_t M = 0;
    const sem::Type* T = nullptr;
    if (!match_mat(ty, N, M, T)) {
      return false;
    }
    return state.CloseNumber(N) && state.CloseNumber(M) && state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    uint32_t N = state.ClosedNumber(0);
    uint32_t M = state.ClosedNumber(1);
    const sem::Type* T = state.ClosedType(2);
    return build_mat(state, N, M, T);
  }
  std::string str() const override {
    return "mat<N, M, T>";
  }
};

// Builder for 'ptr' types
class ptr_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    storage_class S;
    const sem::Type* T = nullptr;
    if (!match_ptr(ty, S, T)) {
      return false;
    }
    return state.CloseNumber(static_cast<uint32_t>(S)) && state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    auto S = static_cast<storage_class>(state.ClosedNumber(0));
    const sem::Type* T = state.ClosedType(1);
    return build_ptr(state, S, T);
  }
  std::string str() const override {
    return "ptr<S, T>";
  }
};

// Builder for 'array' types
class array_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_array(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_array(state, T);
  }
  std::string str() const override {
    return "array<T>";
  }
};

// Builder for 'sampler' types
class sampler_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_sampler(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_sampler(state);
  }
  std::string str() const override {
    return "sampler";
  }
};

// Builder for 'sampler_comparison' types
class sampler_comparison_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_sampler_comparison(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_sampler_comparison(state);
  }
  std::string str() const override {
    return "sampler_comparison";
  }
};

// Builder for 'texture_1d' types
class texture_1d_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_texture_1d(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_texture_1d(state, T);
  }
  std::string str() const override {
    return "texture_1d<T>";
  }
};

// Builder for 'texture_2d' types
class texture_2d_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_texture_2d(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_texture_2d(state, T);
  }
  std::string str() const override {
    return "texture_2d<T>";
  }
};

// Builder for 'texture_2d_array' types
class texture_2d_array_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_texture_2d_array(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_texture_2d_array(state, T);
  }
  std::string str() const override {
    return "texture_2d_array<T>";
  }
};

// Builder for 'texture_3d' types
class texture_3d_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_texture_3d(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_texture_3d(state, T);
  }
  std::string str() const override {
    return "texture_3d<T>";
  }
};

// Builder for 'texture_cube' types
class texture_cube_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_texture_cube(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_texture_cube(state, T);
  }
  std::string str() const override {
    return "texture_cube<T>";
  }
};

// Builder for 'texture_cube_array' types
class texture_cube_array_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_texture_cube_array(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_texture_cube_array(state, T);
  }
  std::string str() const override {
    return "texture_cube_array<T>";
  }
};

// Builder for 'texture_multisampled_2d' types
class texture_multisampled_2d_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    const sem::Type* T = nullptr;
    if (!match_texture_multisampled_2d(ty, T)) {
      return false;
    }
    return state.CloseType(T);
  }
  const sem::Type* Build(BuildState& state) const override {
    const sem::Type* T = state.ClosedType(0);
    return build_texture_multisampled_2d(state, T);
  }
  std::string str() const override {
    return "texture_multisampled_2d<T>";
  }
};

// Builder for 'texture_depth_2d' types
class texture_depth_2d_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_texture_depth_2d(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_texture_depth_2d(state);
  }
  std::string str() const override {
    return "texture_depth_2d";
  }
};

// Builder for 'texture_depth_2d_array' types
class texture_depth_2d_array_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_texture_depth_2d_array(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_texture_depth_2d_array(state);
  }
  std::string str() const override {
    return "texture_depth_2d_array";
  }
};

// Builder for 'texture_depth_cube' types
class texture_depth_cube_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_texture_depth_cube(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_texture_depth_cube(state);
  }
  std::string str() const override {
    return "texture_depth_cube";
  }
};

// Builder for 'texture_depth_cube_array' types
class texture_depth_cube_array_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_texture_depth_cube_array(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_texture_depth_cube_array(state);
  }
  std::string str() const override {
    return "texture_depth_cube_array";
  }
};

// Builder for 'texture_storage_1d' types
class texture_storage_1d_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    texel_format F;
    access_control A;
    if (!match_texture_storage_1d(ty, F, A)) {
      return false;
    }
    return state.CloseNumber(static_cast<uint32_t>(F)) && state.CloseNumber(static_cast<uint32_t>(A));
  }
  const sem::Type* Build(BuildState& state) const override {
    auto F = static_cast<texel_format>(state.ClosedNumber(0));
    auto A = static_cast<access_control>(state.ClosedNumber(1));
    return build_texture_storage_1d(state, F, A);
  }
  std::string str() const override {
    return "texture_storage_1d<F, A>";
  }
};

// Builder for 'texture_storage_2d' types
class texture_storage_2d_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    texel_format F;
    access_control A;
    if (!match_texture_storage_2d(ty, F, A)) {
      return false;
    }
    return state.CloseNumber(static_cast<uint32_t>(F)) && state.CloseNumber(static_cast<uint32_t>(A));
  }
  const sem::Type* Build(BuildState& state) const override {
    auto F = static_cast<texel_format>(state.ClosedNumber(0));
    auto A = static_cast<access_control>(state.ClosedNumber(1));
    return build_texture_storage_2d(state, F, A);
  }
  std::string str() const override {
    return "texture_storage_2d<F, A>";
  }
};

// Builder for 'texture_storage_2d_array' types
class texture_storage_2d_array_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    texel_format F;
    access_control A;
    if (!match_texture_storage_2d_array(ty, F, A)) {
      return false;
    }
    return state.CloseNumber(static_cast<uint32_t>(F)) && state.CloseNumber(static_cast<uint32_t>(A));
  }
  const sem::Type* Build(BuildState& state) const override {
    auto F = static_cast<texel_format>(state.ClosedNumber(0));
    auto A = static_cast<access_control>(state.ClosedNumber(1));
    return build_texture_storage_2d_array(state, F, A);
  }
  std::string str() const override {
    return "texture_storage_2d_array<F, A>";
  }
};

// Builder for 'texture_storage_3d' types
class texture_storage_3d_builder : public Builder {
  bool Match(MatchState& state, const sem::Type* ty) const override {
    texel_format F;
    access_control A;
    if (!match_texture_storage_3d(ty, F, A)) {
      return false;
    }
    return state.CloseNumber(static_cast<uint32_t>(F)) && state.CloseNumber(static_cast<uint32_t>(A));
  }
  const sem::Type* Build(BuildState& state) const override {
    auto F = static_cast<texel_format>(state.ClosedNumber(0));
    auto A = static_cast<access_control>(state.ClosedNumber(1));
    return build_texture_storage_3d(state, F, A);
  }
  std::string str() const override {
    return "texture_storage_3d<F, A>";
  }
};

// Builder for 'texture_external' types
class texture_external_builder : public Builder {
  bool Match(MatchState&, const sem::Type* ty) const override {
    if (!match_texture_external(ty)) {
      return false;
    }
    return true;
  }
  const sem::Type* Build(BuildState& state) const override {
    return build_texture_external(state);
  }
  std::string str() const override {
    return "texture_external";
  }
};

// Matcher for f32, i32 or u32 types
class fiu32_matcher : public Matcher {
  bool Match(MatchState&, const sem::Type* ty) const override {
    return match_f32(ty) || match_i32(ty) || match_u32(ty);
  }
  std::string str() const override {
    return "f32, i32 or u32";
  }
};
// Matcher for i32 or u32 types
class iu32_matcher : public Matcher {
  bool Match(MatchState&, const sem::Type* ty) const override {
    return match_i32(ty) || match_u32(ty);
  }
  std::string str() const override {
    return "i32 or u32";
  }
};
// Matcher for f32, i32, u32 or bool types
class scalar_matcher : public Matcher {
  bool Match(MatchState&, const sem::Type* ty) const override {
    return match_f32(ty) || match_i32(ty) || match_u32(ty) || match_bool(ty);
  }
  std::string str() const override {
    return "f32, i32, u32 or bool";
  }
};
class f32_texel_format_matcher : public Matcher {
  bool Match(MatchState&, const sem::Type*) const override {
    return true /* TODO */;
  }
  std::string str() const override {
    return "TODO";
  }
};

class i32_texel_format_matcher : public Matcher {
  bool Match(MatchState&, const sem::Type*) const override {
    return true /* TODO */;
  }
  std::string str() const override {
    return "TODO";
  }
};

class u32_texel_format_matcher : public Matcher {
  bool Match(MatchState&, const sem::Type*) const override {
    return true /* TODO */;
  }
  std::string str() const override {
    return "TODO";
  }
};


// IntrinsicTableContext holds the builders and matchers
struct IntrinsicTableContext {
 private:
  OpenTypeMatcher const open_type_0_{0};
  OpenNumberMatcher const open_number_0_{0};
  OpenNumberMatcher const open_number_1_{1};
  bool_builder const bool_builder_;
  f32_builder const f32_builder_;
  i32_builder const i32_builder_;
  u32_builder const u32_builder_;
  vec2_builder const vec2_builder_;
  vec3_builder const vec3_builder_;
  vec4_builder const vec4_builder_;
  vec_builder const vec_builder_;
  mat_builder const mat_builder_;
  ptr_builder const ptr_builder_;
  array_builder const array_builder_;
  sampler_builder const sampler_builder_;
  sampler_comparison_builder const sampler_comparison_builder_;
  texture_1d_builder const texture_1d_builder_;
  texture_2d_builder const texture_2d_builder_;
  texture_2d_array_builder const texture_2d_array_builder_;
  texture_3d_builder const texture_3d_builder_;
  texture_cube_builder const texture_cube_builder_;
  texture_cube_array_builder const texture_cube_array_builder_;
  texture_multisampled_2d_builder const texture_multisampled_2d_builder_;
  texture_depth_2d_builder const texture_depth_2d_builder_;
  texture_depth_2d_array_builder const texture_depth_2d_array_builder_;
  texture_depth_cube_builder const texture_depth_cube_builder_;
  texture_depth_cube_array_builder const texture_depth_cube_array_builder_;
  texture_storage_1d_builder const texture_storage_1d_builder_;
  texture_storage_2d_builder const texture_storage_2d_builder_;
  texture_storage_2d_array_builder const texture_storage_2d_array_builder_;
  texture_storage_3d_builder const texture_storage_3d_builder_;
  texture_external_builder const texture_external_builder_;
  fiu32_matcher const fiu32_matcher_;
  iu32_matcher const iu32_matcher_;
  scalar_matcher const scalar_matcher_;
  f32_texel_format_matcher const f32_texel_format_matcher_;
  i32_texel_format_matcher const i32_texel_format_matcher_;
  u32_texel_format_matcher const u32_texel_format_matcher_;
 public:
  Matcher const * const matchers[38] = {
    &open_type_0_,
    &open_number_0_,
    &open_number_1_,
    &bool_builder_,
    &f32_builder_,
    &i32_builder_,
    &u32_builder_,
    &vec2_builder_,
    &vec3_builder_,
    &vec4_builder_,
    &vec_builder_,
    &mat_builder_,
    &ptr_builder_,
    &array_builder_,
    &sampler_builder_,
    &sampler_comparison_builder_,
    &texture_1d_builder_,
    &texture_2d_builder_,
    &texture_2d_array_builder_,
    &texture_3d_builder_,
    &texture_cube_builder_,
    &texture_cube_array_builder_,
    &texture_multisampled_2d_builder_,
    &texture_depth_2d_builder_,
    &texture_depth_2d_array_builder_,
    &texture_depth_cube_builder_,
    &texture_depth_cube_array_builder_,
    &texture_storage_1d_builder_,
    &texture_storage_2d_builder_,
    &texture_storage_2d_array_builder_,
    &texture_storage_3d_builder_,
    &texture_external_builder_,
    &fiu32_matcher_,
    &iu32_matcher_,
    &scalar_matcher_,
    &f32_texel_format_matcher_,
    &i32_texel_format_matcher_,
    &u32_texel_format_matcher_,
  };
};

// ParameterInfo describes a parameter
struct ParameterInfo {
	// ParameterName const name;
	uint8_t const * const type_stack;
};

// Index value used for open types / numbers that do not have a contraint
constexpr uint8_t kNoMatcher = 255;

// OpenTypeInfo describes an open type
struct OpenTypeInfo {
	const char* name;
	uint8_t const matcher_index;
};

// OpenNumberInfo describes an open number
struct OpenNumberInfo {
	const char* name;
};

// OverloadInfo describes a single function overload
struct OverloadInfo {
  uint8_t const num_parameters;
  uint8_t const num_open_types;
  uint8_t const num_open_numbers;
  OpenTypeInfo const * const open_types;
  OpenNumberInfo const * const open_numbers;
  ParameterInfo const * const parameters;
};

// OverloadInfo describes the overloads of a function
struct IntrinsicInfo {
  uint8_t const num_overloads;
  OverloadInfo const* const overloads;
};

constexpr uint8_t kTypeStacks[] = {
  /* 0 */ 0,
  /* 1 */ 7,
  /* 2 */ 0,
  /* 3 */ 0,
  /* 4 */ 1,
  /* 5 */ 7,
  /* 6 */ 0,
  /* 7 */ 1,
  /* 8 */ 10,
  /* 9 */ 0,
  /* 10 */ 5,
  /* 11 */ 1,
  /* 12 */ 8,
  /* 13 */ 0,
  /* 14 */ 1,
  /* 15 */ 1,
  /* 16 */ 9,
  /* 17 */ 0,
  /* 18 */ 0,
  /* 19 */ 9,
  /* 20 */ 1,
  /* 21 */ 7,
  /* 22 */ 0,
  /* 23 */ 0,
  /* 24 */ 9,
  /* 25 */ 0,
  /* 26 */ 1,
  /* 27 */ 9,
  /* 28 */ 1,
  /* 29 */ 7,
  /* 30 */ 0,
  /* 31 */ 1,
  /* 32 */ 4,
  /* 33 */ 1,
  /* 34 */ 6,
  /* 35 */ 1,
  /* 36 */ 3,
  /* 37 */ 13,
  /* 38 */ 0,
  /* 39 */ 14,
  /* 40 */ 0,
  /* 41 */ 2,
  /* 42 */ 15,
  /* 43 */ 0,
  /* 44 */ 16,
  /* 45 */ 0,
  /* 46 */ 17,
  /* 47 */ 0,
  /* 48 */ 18,
  /* 49 */ 0,
  /* 50 */ 19,
  /* 51 */ 0,
  /* 52 */ 20,
  /* 53 */ 21,
  /* 54 */ 22,
  /* 55 */ 23,
  /* 56 */ 24,
  /* 57 */ 0,
  /* 58 */ 1,
  /* 59 */ 25,
  /* 60 */ 0,
  /* 61 */ 1,
  /* 62 */ 26,
  /* 63 */ 0,
  /* 64 */ 1,
  /* 65 */ 27,
  /* 66 */ 0,
  /* 67 */ 1,
  /* 68 */ 28,
  /* 69 */ 13,
  /* 70 */ 1,
  /* 71 */ 11,
  /* 72 */ 14,
  /* 73 */ 1,
  /* 74 */ 4,
  /* 75 */ 2,
  /* 76 */ 15,
  /* 77 */ 1,
  /* 78 */ 16,
  /* 79 */ 1,
  /* 80 */ 5,
  /* 81 */ 2,
  /* 82 */ 17,
  /* 83 */ 1,
  /* 84 */ 18,
  /* 85 */ 1,
  /* 86 */ 12,
};

constexpr ParameterInfo kParameters[] = {
  { /* [0] */
    /* typeStack */ &kTypeStacks[0],
  },
  { /* [1] */
    /* typeStack */ &kTypeStacks[1],
  },
  { /* [2] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [3] */
    /* typeStack */ &kTypeStacks[5],
  },
  { /* [4] */
    /* typeStack */ &kTypeStacks[8],
  },
  { /* [5] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [6] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [7] */
    /* typeStack */ &kTypeStacks[5],
  },
  { /* [8] */
    /* typeStack */ &kTypeStacks[5],
  },
  { /* [9] */
    /* typeStack */ &kTypeStacks[0],
  },
  { /* [10] */
    /* typeStack */ &kTypeStacks[0],
  },
  { /* [11] */
    /* typeStack */ &kTypeStacks[0],
  },
  { /* [12] */
    /* typeStack */ &kTypeStacks[1],
  },
  { /* [13] */
    /* typeStack */ &kTypeStacks[1],
  },
  { /* [14] */
    /* typeStack */ &kTypeStacks[1],
  },
  { /* [15] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [16] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [17] */
    /* typeStack */ &kTypeStacks[12],
  },
  { /* [18] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [19] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [20] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [21] */
    /* typeStack */ &kTypeStacks[5],
  },
  { /* [22] */
    /* typeStack */ &kTypeStacks[5],
  },
  { /* [23] */
    /* typeStack */ &kTypeStacks[5],
  },
  { /* [24] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [25] */
    /* typeStack */ &kTypeStacks[16],
  },
  { /* [26] */
    /* typeStack */ &kTypeStacks[5],
  },
  { /* [27] */
    /* typeStack */ &kTypeStacks[19],
  },
  { /* [28] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [29] */
    /* typeStack */ &kTypeStacks[0],
  },
  { /* [30] */
    /* typeStack */ &kTypeStacks[5],
  },
  { /* [31] */
    /* typeStack */ &kTypeStacks[1],
  },
  { /* [32] */
    /* typeStack */ &kTypeStacks[0],
  },
  { /* [33] */
    /* typeStack */ &kTypeStacks[0],
  },
  { /* [34] */
    /* typeStack */ &kTypeStacks[1],
  },
  { /* [35] */
    /* typeStack */ &kTypeStacks[1],
  },
  { /* [36] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [37] */
    /* typeStack */ &kTypeStacks[24],
  },
  { /* [38] */
    /* typeStack */ &kTypeStacks[5],
  },
  { /* [39] */
    /* typeStack */ &kTypeStacks[27],
  },
  { /* [40] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [41] */
    /* typeStack */ &kTypeStacks[34],
  },
  { /* [42] */
    /* typeStack */ &kTypeStacks[36],
  },
  { /* [43] */
    /* typeStack */ &kTypeStacks[37],
  },
  { /* [44] */
    /* typeStack */ &kTypeStacks[39],
  },
  { /* [45] */
    /* typeStack */ &kTypeStacks[39],
  },
  { /* [46] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [47] */
    /* typeStack */ &kTypeStacks[42],
  },
  { /* [48] */
    /* typeStack */ &kTypeStacks[42],
  },
  { /* [49] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [50] */
    /* typeStack */ &kTypeStacks[44],
  },
  { /* [51] */
    /* typeStack */ &kTypeStacks[44],
  },
  { /* [52] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [53] */
    /* typeStack */ &kTypeStacks[46],
  },
  { /* [54] */
    /* typeStack */ &kTypeStacks[46],
  },
  { /* [55] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [56] */
    /* typeStack */ &kTypeStacks[48],
  },
  { /* [57] */
    /* typeStack */ &kTypeStacks[48],
  },
  { /* [58] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [59] */
    /* typeStack */ &kTypeStacks[50],
  },
  { /* [60] */
    /* typeStack */ &kTypeStacks[52],
  },
  { /* [61] */
    /* typeStack */ &kTypeStacks[52],
  },
  { /* [62] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [63] */
    /* typeStack */ &kTypeStacks[53],
  },
  { /* [64] */
    /* typeStack */ &kTypeStacks[53],
  },
  { /* [65] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [66] */
    /* typeStack */ &kTypeStacks[54],
  },
  { /* [67] */
    /* typeStack */ &kTypeStacks[54],
  },
  { /* [68] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [69] */
    /* typeStack */ &kTypeStacks[55],
  },
  { /* [70] */
    /* typeStack */ &kTypeStacks[55],
  },
  { /* [71] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [72] */
    /* typeStack */ &kTypeStacks[56],
  },
  { /* [73] */
    /* typeStack */ &kTypeStacks[59],
  },
  { /* [74] */
    /* typeStack */ &kTypeStacks[62],
  },
  { /* [75] */
    /* typeStack */ &kTypeStacks[65],
  },
  { /* [76] */
    /* typeStack */ &kTypeStacks[68],
  },
  { /* [77] */
    /* typeStack */ &kTypeStacks[69],
  },
  { /* [78] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [79] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [80] */
    /* typeStack */ &kTypeStacks[72],
  },
  { /* [81] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [82] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [83] */
    /* typeStack */ &kTypeStacks[72],
  },
  { /* [84] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [85] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [86] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [87] */
    /* typeStack */ &kTypeStacks[76],
  },
  { /* [88] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [89] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [90] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [91] */
    /* typeStack */ &kTypeStacks[76],
  },
  { /* [92] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [93] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [94] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [95] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [96] */
    /* typeStack */ &kTypeStacks[78],
  },
  { /* [97] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [98] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [99] */
    /* typeStack */ &kTypeStacks[78],
  },
  { /* [100] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [101] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [102] */
    /* typeStack */ &kTypeStacks[80],
  },
  { /* [103] */
    /* typeStack */ &kTypeStacks[82],
  },
  { /* [104] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [105] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [106] */
    /* typeStack */ &kTypeStacks[84],
  },
  { /* [107] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [108] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [109] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [110] */
    /* typeStack */ &kTypeStacks[52],
  },
  { /* [111] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [112] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [113] */
    /* typeStack */ &kTypeStacks[52],
  },
  { /* [114] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [115] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [116] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [117] */
    /* typeStack */ &kTypeStacks[53],
  },
  { /* [118] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [119] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [120] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [121] */
    /* typeStack */ &kTypeStacks[53],
  },
  { /* [122] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [123] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [124] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [125] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [126] */
    /* typeStack */ &kTypeStacks[54],
  },
  { /* [127] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [128] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [129] */
    /* typeStack */ &kTypeStacks[55],
  },
  { /* [130] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [131] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [132] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [133] */
    /* typeStack */ &kTypeStacks[68],
  },
  { /* [134] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [135] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [136] */
    /* typeStack */ &kTypeStacks[72],
  },
  { /* [137] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [138] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [139] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [140] */
    /* typeStack */ &kTypeStacks[72],
  },
  { /* [141] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [142] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [143] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [144] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [145] */
    /* typeStack */ &kTypeStacks[76],
  },
  { /* [146] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [147] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [148] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [149] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [150] */
    /* typeStack */ &kTypeStacks[76],
  },
  { /* [151] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [152] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [153] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [154] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [155] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [156] */
    /* typeStack */ &kTypeStacks[78],
  },
  { /* [157] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [158] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [159] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [160] */
    /* typeStack */ &kTypeStacks[78],
  },
  { /* [161] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [162] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [163] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [164] */
    /* typeStack */ &kTypeStacks[80],
  },
  { /* [165] */
    /* typeStack */ &kTypeStacks[82],
  },
  { /* [166] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [167] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [168] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [169] */
    /* typeStack */ &kTypeStacks[84],
  },
  { /* [170] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [171] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [172] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [173] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [174] */
    /* typeStack */ &kTypeStacks[52],
  },
  { /* [175] */
    /* typeStack */ &kTypeStacks[86],
  },
  { /* [176] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [177] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [178] */
    /* typeStack */ &kTypeStacks[52],
  },
  { /* [179] */
    /* typeStack */ &kTypeStacks[86],
  },
  { /* [180] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [181] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [182] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [183] */
    /* typeStack */ &kTypeStacks[53],
  },
  { /* [184] */
    /* typeStack */ &kTypeStacks[86],
  },
  { /* [185] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [186] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [187] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [188] */
    /* typeStack */ &kTypeStacks[53],
  },
  { /* [189] */
    /* typeStack */ &kTypeStacks[86],
  },
  { /* [190] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [191] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [192] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [193] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [194] */
    /* typeStack */ &kTypeStacks[54],
  },
  { /* [195] */
    /* typeStack */ &kTypeStacks[86],
  },
  { /* [196] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [197] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [198] */
    /* typeStack */ &kTypeStacks[55],
  },
  { /* [199] */
    /* typeStack */ &kTypeStacks[86],
  },
  { /* [200] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [201] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [202] */
    /* typeStack */ &kTypeStacks[4],
  },
  { /* [203] */
    /* typeStack */ &kTypeStacks[72],
  },
  { /* [204] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [205] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [206] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [207] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [208] */
    /* typeStack */ &kTypeStacks[72],
  },
  { /* [209] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [210] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [211] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [212] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [213] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [214] */
    /* typeStack */ &kTypeStacks[76],
  },
  { /* [215] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [216] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [217] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [218] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [219] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [220] */
    /* typeStack */ &kTypeStacks[76],
  },
  { /* [221] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [222] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [223] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [224] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [225] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [226] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [227] */
    /* typeStack */ &kTypeStacks[78],
  },
  { /* [228] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [229] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [230] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [231] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [232] */
    /* typeStack */ &kTypeStacks[78],
  },
  { /* [233] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [234] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [235] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [236] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [237] */
    /* typeStack */ &kTypeStacks[80],
  },
  { /* [238] */
    /* typeStack */ &kTypeStacks[82],
  },
  { /* [239] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [240] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [241] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [242] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [243] */
    /* typeStack */ &kTypeStacks[84],
  },
  { /* [244] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [245] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [246] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [247] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [248] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [249] */
    /* typeStack */ &kTypeStacks[52],
  },
  { /* [250] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [251] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [252] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [253] */
    /* typeStack */ &kTypeStacks[52],
  },
  { /* [254] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [255] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [256] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [257] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [258] */
    /* typeStack */ &kTypeStacks[53],
  },
  { /* [259] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [260] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [261] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [262] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [263] */
    /* typeStack */ &kTypeStacks[53],
  },
  { /* [264] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [265] */
    /* typeStack */ &kTypeStacks[32],
  },
  { /* [266] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [267] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [268] */
    /* typeStack */ &kTypeStacks[74],
  },
  { /* [269] */
    /* typeStack */ &kTypeStacks[54],
  },
  { /* [270] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [271] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [272] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [273] */
    /* typeStack */ &kTypeStacks[55],
  },
  { /* [274] */
    /* typeStack */ &kTypeStacks[71],
  },
  { /* [275] */
    /* typeStack */ &kTypeStacks[10],
  },
  { /* [276] */
    /* typeStack */ &kTypeStacks[41],
  },
  { /* [277] */
    /* typeStack */ &kTypeStacks[41],
  },
};

constexpr OpenTypeInfo kOpenTypes[] = {
  { /* [0] */
    /* name */ "T",
    /* type matcher */ 29,
  },
  { /* [1] */
    /* name */ "T",
    /* type matcher */ kNoMatcher,
  },
  { /* [2] */
    /* name */ "T",
    /* type matcher */ 30,
  },
  { /* [3] */
    /* name */ "T",
    /* type matcher */ 31,
  },
};

constexpr OpenNumberInfo kOpenNumbers[] = {
  { /* [0] */
    /* name */ "N",
  },
  { /* [1] */
    /* name */ "N",
  },
  { /* [2] */
    /* name */ "M",
  },
  { /* [3] */
    /* name */ "S",
  },
  { /* [4] */
    /* name */ "N",
  },
  { /* [5] */
    /* name */ "S",
  },
  { /* [6] */
    /* name */ "F",
  },
  { /* [7] */
    /* name */ "A",
  },
};

constexpr OverloadInfo kOverloads[] = {
  { /* [0] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[0],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[0],
  },
  { /* [1] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 1,
    /* open types */ &kOpenTypes[0],
    /* open numbers */ &kOpenNumbers[0],
    /* parameters */ &kParameters[1],
  },
  { /* [2] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[2],
  },
  { /* [3] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 1,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[0],
    /* parameters */ &kParameters[3],
  },
  { /* [4] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 1,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[0],
    /* parameters */ &kParameters[1],
  },
  { /* [5] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[4],
  },
  { /* [6] */
    /* num parameters */ 2,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[5],
  },
  { /* [7] */
    /* num parameters */ 2,
    /* num open types */ 0,
    /* num open numbers */ 1,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[0],
    /* parameters */ &kParameters[7],
  },
  { /* [8] */
    /* num parameters */ 3,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[0],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[9],
  },
  { /* [9] */
    /* num parameters */ 3,
    /* num open types */ 1,
    /* num open numbers */ 1,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ &kOpenNumbers[0],
    /* parameters */ &kParameters[12],
  },
  { /* [10] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[2],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[0],
  },
  { /* [11] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 1,
    /* open types */ &kOpenTypes[2],
    /* open numbers */ &kOpenNumbers[0],
    /* parameters */ &kParameters[1],
  },
  { /* [12] */
    /* num parameters */ 2,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[15],
  },
  { /* [13] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 2,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[1],
    /* parameters */ &kParameters[17],
  },
  { /* [14] */
    /* num parameters */ 3,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[18],
  },
  { /* [15] */
    /* num parameters */ 3,
    /* num open types */ 0,
    /* num open numbers */ 1,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[0],
    /* parameters */ &kParameters[21],
  },
  { /* [16] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 1,
    /* open types */ &kOpenTypes[2],
    /* open numbers */ &kOpenNumbers[3],
    /* parameters */ &kParameters[24],
  },
  { /* [17] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 2,
    /* open types */ &kOpenTypes[2],
    /* open numbers */ &kOpenNumbers[4],
    /* parameters */ &kParameters[26],
  },
  { /* [18] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[2],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[28],
  },
  { /* [19] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 1,
    /* open types */ &kOpenTypes[2],
    /* open numbers */ &kOpenNumbers[0],
    /* parameters */ &kParameters[30],
  },
  { /* [20] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[0],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[32],
  },
  { /* [21] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 1,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ &kOpenNumbers[0],
    /* parameters */ &kParameters[34],
  },
  { /* [22] */
    /* num parameters */ 2,
    /* num open types */ 0,
    /* num open numbers */ 1,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[3],
    /* parameters */ &kParameters[36],
  },
  { /* [23] */
    /* num parameters */ 2,
    /* num open types */ 0,
    /* num open numbers */ 2,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[4],
    /* parameters */ &kParameters[38],
  },
  { /* [24] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[40],
  },
  { /* [25] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[41],
  },
  { /* [26] */
    /* num parameters */ 3,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[3],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[9],
  },
  { /* [27] */
    /* num parameters */ 3,
    /* num open types */ 1,
    /* num open numbers */ 1,
    /* open types */ &kOpenTypes[3],
    /* open numbers */ &kOpenNumbers[0],
    /* parameters */ &kParameters[12],
  },
  { /* [28] */
    /* num parameters */ 0,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ nullptr,
  },
  { /* [29] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[42],
  },
  { /* [30] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[43],
  },
  { /* [31] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[44],
  },
  { /* [32] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[45],
  },
  { /* [33] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[47],
  },
  { /* [34] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[48],
  },
  { /* [35] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[50],
  },
  { /* [36] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[51],
  },
  { /* [37] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[53],
  },
  { /* [38] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[54],
  },
  { /* [39] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[56],
  },
  { /* [40] */
    /* num parameters */ 2,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[57],
  },
  { /* [41] */
    /* num parameters */ 1,
    /* num open types */ 1,
    /* num open numbers */ 0,
    /* open types */ &kOpenTypes[1],
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[59],
  },
  { /* [42] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[60],
  },
  { /* [43] */
    /* num parameters */ 2,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[61],
  },
  { /* [44] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[63],
  },
  { /* [45] */
    /* num parameters */ 2,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[64],
  },
  { /* [46] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[66],
  },
  { /* [47] */
    /* num parameters */ 2,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[67],
  },
  { /* [48] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[69],
  },
  { /* [49] */
    /* num parameters */ 2,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[70],
  },
  { /* [50] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 2,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[6],
    /* parameters */ &kParameters[72],
  },
  { /* [51] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 2,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[6],
    /* parameters */ &kParameters[73],
  },
  { /* [52] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 2,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[6],
    /* parameters */ &kParameters[74],
  },
  { /* [53] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 2,
    /* open types */ nullptr,
    /* open numbers */ &kOpenNumbers[6],
    /* parameters */ &kParameters[75],
  },
  { /* [54] */
    /* num parameters */ 1,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[76],
  },
  { /* [55] */
    /* num parameters */ 3,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[77],
  },
  { /* [56] */
    /* num parameters */ 3,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[80],
  },
  { /* [57] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[83],
  },
  { /* [58] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[87],
  },
  { /* [59] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[91],
  },
  { /* [60] */
    /* num parameters */ 3,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[96],
  },
  { /* [61] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[99],
  },
  { /* [62] */
    /* num parameters */ 3,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[103],
  },
  { /* [63] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[106],
  },
  { /* [64] */
    /* num parameters */ 3,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[110],
  },
  { /* [65] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[113],
  },
  { /* [66] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[117],
  },
  { /* [67] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[121],
  },
  { /* [68] */
    /* num parameters */ 3,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[126],
  },
  { /* [69] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[129],
  },
  { /* [70] */
    /* num parameters */ 3,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[133],
  },
  { /* [71] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[136],
  },
  { /* [72] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[140],
  },
  { /* [73] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[145],
  },
  { /* [74] */
    /* num parameters */ 6,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[150],
  },
  { /* [75] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[156],
  },
  { /* [76] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[160],
  },
  { /* [77] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[165],
  },
  { /* [78] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[169],
  },
  { /* [79] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[174],
  },
  { /* [80] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[178],
  },
  { /* [81] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[183],
  },
  { /* [82] */
    /* num parameters */ 6,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[188],
  },
  { /* [83] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[194],
  },
  { /* [84] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[198],
  },
  { /* [85] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[203],
  },
  { /* [86] */
    /* num parameters */ 6,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[208],
  },
  { /* [87] */
    /* num parameters */ 6,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[214],
  },
  { /* [88] */
    /* num parameters */ 7,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[220],
  },
  { /* [89] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[227],
  },
  { /* [90] */
    /* num parameters */ 6,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[232],
  },
  { /* [91] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[238],
  },
  { /* [92] */
    /* num parameters */ 6,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[243],
  },
  { /* [93] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[249],
  },
  { /* [94] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[253],
  },
  { /* [95] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[258],
  },
  { /* [96] */
    /* num parameters */ 6,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[263],
  },
  { /* [97] */
    /* num parameters */ 4,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[269],
  },
  { /* [98] */
    /* num parameters */ 5,
    /* num open types */ 0,
    /* num open numbers */ 0,
    /* open types */ nullptr,
    /* open numbers */ nullptr,
    /* parameters */ &kParameters[273],
  },
};
constexpr IntrinsicInfo kIntrinsicTableData[82] = {
  { /* [0] kAbsInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[1],
  },
  { /* [1] kAcosInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [2] kAllInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[4],
  },
  { /* [3] kAnyInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[4],
  },
  { /* [4] kArrayLengthInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[5],
  },
  { /* [5] kAsinInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [6] kAtanInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [7] kAtan2Info */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[7],
  },
  { /* [8] kCeilInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [9] kClampInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[9],
  },
  { /* [10] kCosInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [11] kCoshInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [12] kCountOneBitsInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[11],
  },
  { /* [13] kCrossInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[12],
  },
  { /* [14] kDeterminantInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[13],
  },
  { /* [15] kDistanceInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[7],
  },
  { /* [16] kDotInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[7],
  },
  { /* [17] kDpdxInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [18] kDpdxCoarseInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [19] kDpdxFineInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [20] kDpdyInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [21] kDpdyCoarseInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [22] kDpdyFineInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [23] kExpInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [24] kExp2Info */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [25] kFaceForwardInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[15],
  },
  { /* [26] kFloorInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [27] kFmaInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[15],
  },
  { /* [28] kFractInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [29] kFrexpInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[17],
  },
  { /* [30] kFwidthInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [31] kFwidthCoarseInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [32] kFwidthFineInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [33] kInverseSqrtInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [34] kIsFiniteInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [35] kIsInfInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [36] kIsNanInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [37] kIsNormalInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [38] kLdexpInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[19],
  },
  { /* [39] kLengthInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [40] kLogInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [41] kLog2Info */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [42] kMaxInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[21],
  },
  { /* [43] kMinInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[21],
  },
  { /* [44] kMixInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[15],
  },
  { /* [45] kModfInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[23],
  },
  { /* [46] kNormalizeInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[3],
  },
  { /* [47] kPack2x16FloatInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[24],
  },
  { /* [48] kPack2x16SnormInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[24],
  },
  { /* [49] kPack2x16UnormInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[24],
  },
  { /* [50] kPack4x8SnormInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[25],
  },
  { /* [51] kPack4x8UnormInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[25],
  },
  { /* [52] kPowInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[7],
  },
  { /* [53] kReflectInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[7],
  },
  { /* [54] kReverseBitsInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[11],
  },
  { /* [55] kRoundInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [56] kSelectInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[27],
  },
  { /* [57] kSignInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [58] kSinInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [59] kSinhInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [60] kSmoothStepInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[15],
  },
  { /* [61] kSqrtInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [62] kStepInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[7],
  },
  { /* [63] kStorageBarrierInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[28],
  },
  { /* [64] kTanInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [65] kTanhInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [66] kTruncInfo */
    /* num overloads */ 2,
    /* overloads */ &kOverloads[3],
  },
  { /* [67] kUnpack2x16FloatInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[29],
  },
  { /* [68] kUnpack2x16SnormInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[29],
  },
  { /* [69] kUnpack2x16UnormInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[29],
  },
  { /* [70] kUnpack4x8SnormInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[29],
  },
  { /* [71] kUnpack4x8UnormInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[29],
  },
  { /* [72] kWorkgroupBarrierInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[28],
  },
  { /* [73] kTextureDimensionsInfo */
    /* num overloads */ 25,
    /* overloads */ &kOverloads[54],
  },
  { /* [74] kTextureNumLayersInfo */
    /* num overloads */ 5,
    /* overloads */ &kOverloads[52],
  },
  { /* [75] kTextureNumLevelsInfo */
    /* num overloads */ 9,
    /* overloads */ &kOverloads[48],
  },
  { /* [76] kTextureNumSamplesInfo */
    /* num overloads */ 1,
    /* overloads */ &kOverloads[41],
  },
  { /* [77] kTextureSampleInfo */
    /* num overloads */ 16,
    /* overloads */ &kOverloads[70],
  },
  { /* [78] kTextureSampleBiasInfo */
    /* num overloads */ 8,
    /* overloads */ &kOverloads[78],
  },
  { /* [79] kTextureSampleCompareInfo */
    /* num overloads */ 6,
    /* overloads */ &kOverloads[84],
  },
  { /* [80] kTextureSampleGradInfo */
    /* num overloads */ 8,
    /* overloads */ &kOverloads[92],
  },
  { /* [81] kTextureSampleLevelInfo */
    /* num overloads */ 15,
    /* overloads */ &kOverloads[70],
  },
};
