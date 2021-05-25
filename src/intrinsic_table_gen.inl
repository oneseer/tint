/// TypeMatcher for 'bool' types
class bool_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool bool_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_bool(ty)) {
    return false;
  }
  return true;
}

const sem::Type* bool_builder::Build(MatchState& state) const {
  return build_bool(state);
}

std::string bool_builder::str() const {
  return "bool";
}

/// TypeMatcher for 'f32' types
class f32_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool f32_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_f32(ty)) {
    return false;
  }
  return true;
}

const sem::Type* f32_builder::Build(MatchState& state) const {
  return build_f32(state);
}

std::string f32_builder::str() const {
  return "f32";
}

/// TypeMatcher for 'i32' types
class i32_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool i32_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_i32(ty)) {
    return false;
  }
  return true;
}

const sem::Type* i32_builder::Build(MatchState& state) const {
  return build_i32(state);
}

std::string i32_builder::str() const {
  return "i32";
}

/// TypeMatcher for 'u32' types
class u32_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool u32_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_u32(ty)) {
    return false;
  }
  return true;
}

const sem::Type* u32_builder::Build(MatchState& state) const {
  return build_u32(state);
}

std::string u32_builder::str() const {
  return "u32";
}

/// TypeMatcher for 'vec2' types
class vec2_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool vec2_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_vec2(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* vec2_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_vec2(state, T);
}

std::string vec2_builder::str() const {
  return "vec2<T>";
}

/// TypeMatcher for 'vec3' types
class vec3_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool vec3_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_vec3(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* vec3_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_vec3(state, T);
}

std::string vec3_builder::str() const {
  return "vec3<T>";
}

/// TypeMatcher for 'vec4' types
class vec4_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool vec4_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_vec4(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* vec4_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_vec4(state, T);
}

std::string vec4_builder::str() const {
  return "vec4<T>";
}

/// TypeMatcher for 'vec' types
class vec_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool vec_builder::Match(MatchState& state, const sem::Type* ty) const {
  uint32_t N = 0;
  const sem::Type* T = nullptr;
  if (!match_vec(ty, N, T)) {
    return false;
  }
  return state.Match(N) && state.Match(T);
}

const sem::Type* vec_builder::Build(MatchState& state) const {
  uint32_t N = state.ClosedNumber(0);
  const sem::Type* T = state.ClosedType(1);
  return build_vec(state, N, T);
}

std::string vec_builder::str() const {
  return "vec<N, T>";
}

/// TypeMatcher for 'mat' types
class mat_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool mat_builder::Match(MatchState& state, const sem::Type* ty) const {
  uint32_t N = 0;
  uint32_t M = 0;
  const sem::Type* T = nullptr;
  if (!match_mat(ty, N, M, T)) {
    return false;
  }
  return state.Match(N) && state.Match(M) && state.Match(T);
}

const sem::Type* mat_builder::Build(MatchState& state) const {
  uint32_t N = state.ClosedNumber(0);
  uint32_t M = state.ClosedNumber(1);
  const sem::Type* T = state.ClosedType(2);
  return build_mat(state, N, M, T);
}

std::string mat_builder::str() const {
  return "mat<N, M, T>";
}

/// TypeMatcher for 'ptr' types
class ptr_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool ptr_builder::Match(MatchState& state, const sem::Type* ty) const {
  storage_class S;
  const sem::Type* T = nullptr;
  if (!match_ptr(ty, S, T)) {
    return false;
  }
  return state.Match(static_cast<uint32_t>(S)) && state.Match(T);
}

const sem::Type* ptr_builder::Build(MatchState& state) const {
  auto S = static_cast<storage_class>(state.ClosedNumber(0));
  const sem::Type* T = state.ClosedType(1);
  return build_ptr(state, S, T);
}

std::string ptr_builder::str() const {
  return "ptr<S, T>";
}

/// TypeMatcher for 'array' types
class array_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool array_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_array(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* array_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_array(state, T);
}

std::string array_builder::str() const {
  return "array<T>";
}

/// TypeMatcher for 'sampler' types
class sampler_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool sampler_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_sampler(ty)) {
    return false;
  }
  return true;
}

const sem::Type* sampler_builder::Build(MatchState& state) const {
  return build_sampler(state);
}

std::string sampler_builder::str() const {
  return "sampler";
}

/// TypeMatcher for 'sampler_comparison' types
class sampler_comparison_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool sampler_comparison_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_sampler_comparison(ty)) {
    return false;
  }
  return true;
}

const sem::Type* sampler_comparison_builder::Build(MatchState& state) const {
  return build_sampler_comparison(state);
}

std::string sampler_comparison_builder::str() const {
  return "sampler_comparison";
}

/// TypeMatcher for 'texture_1d' types
class texture_1d_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_1d_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_texture_1d(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* texture_1d_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_texture_1d(state, T);
}

std::string texture_1d_builder::str() const {
  return "texture_1d<T>";
}

/// TypeMatcher for 'texture_2d' types
class texture_2d_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_2d_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_texture_2d(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* texture_2d_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_texture_2d(state, T);
}

std::string texture_2d_builder::str() const {
  return "texture_2d<T>";
}

/// TypeMatcher for 'texture_2d_array' types
class texture_2d_array_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_2d_array_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_texture_2d_array(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* texture_2d_array_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_texture_2d_array(state, T);
}

std::string texture_2d_array_builder::str() const {
  return "texture_2d_array<T>";
}

/// TypeMatcher for 'texture_3d' types
class texture_3d_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_3d_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_texture_3d(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* texture_3d_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_texture_3d(state, T);
}

std::string texture_3d_builder::str() const {
  return "texture_3d<T>";
}

/// TypeMatcher for 'texture_cube' types
class texture_cube_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_cube_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_texture_cube(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* texture_cube_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_texture_cube(state, T);
}

std::string texture_cube_builder::str() const {
  return "texture_cube<T>";
}

/// TypeMatcher for 'texture_cube_array' types
class texture_cube_array_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_cube_array_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_texture_cube_array(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* texture_cube_array_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_texture_cube_array(state, T);
}

std::string texture_cube_array_builder::str() const {
  return "texture_cube_array<T>";
}

/// TypeMatcher for 'texture_multisampled_2d' types
class texture_multisampled_2d_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_multisampled_2d_builder::Match(MatchState& state, const sem::Type* ty) const {
  const sem::Type* T = nullptr;
  if (!match_texture_multisampled_2d(ty, T)) {
    return false;
  }
  return state.Match(T);
}

const sem::Type* texture_multisampled_2d_builder::Build(MatchState& state) const {
  const sem::Type* T = state.ClosedType(0);
  return build_texture_multisampled_2d(state, T);
}

std::string texture_multisampled_2d_builder::str() const {
  return "texture_multisampled_2d<T>";
}

/// TypeMatcher for 'texture_depth_2d' types
class texture_depth_2d_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_depth_2d_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_texture_depth_2d(ty)) {
    return false;
  }
  return true;
}

const sem::Type* texture_depth_2d_builder::Build(MatchState& state) const {
  return build_texture_depth_2d(state);
}

std::string texture_depth_2d_builder::str() const {
  return "texture_depth_2d";
}

/// TypeMatcher for 'texture_depth_2d_array' types
class texture_depth_2d_array_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_depth_2d_array_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_texture_depth_2d_array(ty)) {
    return false;
  }
  return true;
}

const sem::Type* texture_depth_2d_array_builder::Build(MatchState& state) const {
  return build_texture_depth_2d_array(state);
}

std::string texture_depth_2d_array_builder::str() const {
  return "texture_depth_2d_array";
}

/// TypeMatcher for 'texture_depth_cube' types
class texture_depth_cube_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_depth_cube_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_texture_depth_cube(ty)) {
    return false;
  }
  return true;
}

const sem::Type* texture_depth_cube_builder::Build(MatchState& state) const {
  return build_texture_depth_cube(state);
}

std::string texture_depth_cube_builder::str() const {
  return "texture_depth_cube";
}

/// TypeMatcher for 'texture_depth_cube_array' types
class texture_depth_cube_array_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_depth_cube_array_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_texture_depth_cube_array(ty)) {
    return false;
  }
  return true;
}

const sem::Type* texture_depth_cube_array_builder::Build(MatchState& state) const {
  return build_texture_depth_cube_array(state);
}

std::string texture_depth_cube_array_builder::str() const {
  return "texture_depth_cube_array";
}

/// TypeMatcher for 'texture_storage_1d' types
class texture_storage_1d_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_storage_1d_builder::Match(MatchState& state, const sem::Type* ty) const {
  texel_format F;
  access_control A;
  if (!match_texture_storage_1d(ty, F, A)) {
    return false;
  }
  return state.Match(static_cast<uint32_t>(F)) && state.Match(static_cast<uint32_t>(A));
}

const sem::Type* texture_storage_1d_builder::Build(MatchState& state) const {
  auto F = static_cast<texel_format>(state.ClosedNumber(0));
  auto A = static_cast<access_control>(state.ClosedNumber(1));
  return build_texture_storage_1d(state, F, A);
}

std::string texture_storage_1d_builder::str() const {
  return "texture_storage_1d<F, A>";
}

/// TypeMatcher for 'texture_storage_2d' types
class texture_storage_2d_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_storage_2d_builder::Match(MatchState& state, const sem::Type* ty) const {
  texel_format F;
  access_control A;
  if (!match_texture_storage_2d(ty, F, A)) {
    return false;
  }
  return state.Match(static_cast<uint32_t>(F)) && state.Match(static_cast<uint32_t>(A));
}

const sem::Type* texture_storage_2d_builder::Build(MatchState& state) const {
  auto F = static_cast<texel_format>(state.ClosedNumber(0));
  auto A = static_cast<access_control>(state.ClosedNumber(1));
  return build_texture_storage_2d(state, F, A);
}

std::string texture_storage_2d_builder::str() const {
  return "texture_storage_2d<F, A>";
}

/// TypeMatcher for 'texture_storage_2d_array' types
class texture_storage_2d_array_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_storage_2d_array_builder::Match(MatchState& state, const sem::Type* ty) const {
  texel_format F;
  access_control A;
  if (!match_texture_storage_2d_array(ty, F, A)) {
    return false;
  }
  return state.Match(static_cast<uint32_t>(F)) && state.Match(static_cast<uint32_t>(A));
}

const sem::Type* texture_storage_2d_array_builder::Build(MatchState& state) const {
  auto F = static_cast<texel_format>(state.ClosedNumber(0));
  auto A = static_cast<access_control>(state.ClosedNumber(1));
  return build_texture_storage_2d_array(state, F, A);
}

std::string texture_storage_2d_array_builder::str() const {
  return "texture_storage_2d_array<F, A>";
}

/// TypeMatcher for 'texture_storage_3d' types
class texture_storage_3d_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_storage_3d_builder::Match(MatchState& state, const sem::Type* ty) const {
  texel_format F;
  access_control A;
  if (!match_texture_storage_3d(ty, F, A)) {
    return false;
  }
  return state.Match(static_cast<uint32_t>(F)) && state.Match(static_cast<uint32_t>(A));
}

const sem::Type* texture_storage_3d_builder::Build(MatchState& state) const {
  auto F = static_cast<texel_format>(state.ClosedNumber(0));
  auto A = static_cast<access_control>(state.ClosedNumber(1));
  return build_texture_storage_3d(state, F, A);
}

std::string texture_storage_3d_builder::str() const {
  return "texture_storage_3d<F, A>";
}

/// TypeMatcher for 'texture_external' types
class texture_external_builder : public TypeMatcher {
 public:
 /// @param state the MatchState
 /// @param ty the type to check
 /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
 /// @param state the MatchState
 /// @return the expected type
  const sem::Type* Build(MatchState& state) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool texture_external_builder::Match(MatchState&, const sem::Type* ty) const {
  if (!match_texture_external(ty)) {
    return false;
  }
  return true;
}

const sem::Type* texture_external_builder::Build(MatchState& state) const {
  return build_texture_external(state);
}

std::string texture_external_builder::str() const {
  return "texture_external";
}

/// TypeMatcher for 'fiu32'
class fiu32_matcher : public TypeMatcher {
 public:
  /// @param state the MatchState
  /// @param ty the type to check
  /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool fiu32_matcher::Match(MatchState&, const sem::Type* ty) const {
  return match_f32(ty) || match_i32(ty) || match_u32(ty);
}

std::string fiu32_matcher::str() const {
  return "f32, i32 or u32";
}

/// TypeMatcher for 'iu32'
class iu32_matcher : public TypeMatcher {
 public:
  /// @param state the MatchState
  /// @param ty the type to check
  /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool iu32_matcher::Match(MatchState&, const sem::Type* ty) const {
  return match_i32(ty) || match_u32(ty);
}

std::string iu32_matcher::str() const {
  return "i32 or u32";
}

/// TypeMatcher for 'scalar'
class scalar_matcher : public TypeMatcher {
 public:
  /// @param state the MatchState
  /// @param ty the type to check
  /// @return true if the type matches
  bool Match(MatchState& state, const sem::Type* ty) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool scalar_matcher::Match(MatchState&, const sem::Type* ty) const {
  return match_f32(ty) || match_i32(ty) || match_u32(ty) || match_bool(ty);
}

std::string scalar_matcher::str() const {
  return "f32, i32, u32 or bool";
}

/// NumberMatcher for f32_texel_format enums
class f32_texel_format_matcher : public NumberMatcher {
 public:
 /// @param state the MatchState
 /// @param n the enum value as a uint32_t
 /// @return true if the enum value matches the set
  bool Match(MatchState& state, uint32_t n) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool f32_texel_format_matcher::Match(MatchState&, uint32_t) const {
  return true /* TODO */;
}

std::string f32_texel_format_matcher::str() const {
  return "TODO";
}

/// NumberMatcher for i32_texel_format enums
class i32_texel_format_matcher : public NumberMatcher {
 public:
 /// @param state the MatchState
 /// @param n the enum value as a uint32_t
 /// @return true if the enum value matches the set
  bool Match(MatchState& state, uint32_t n) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool i32_texel_format_matcher::Match(MatchState&, uint32_t) const {
  return true /* TODO */;
}

std::string i32_texel_format_matcher::str() const {
  return "TODO";
}

/// NumberMatcher for u32_texel_format enums
class u32_texel_format_matcher : public NumberMatcher {
 public:
 /// @param state the MatchState
 /// @param n the enum value as a uint32_t
 /// @return true if the enum value matches the set
  bool Match(MatchState& state, uint32_t n) const override;
  /// @return a string representation of the matcher.
  std::string str() const override;
};

bool u32_texel_format_matcher::Match(MatchState&, uint32_t) const {
  return true /* TODO */;
}

std::string u32_texel_format_matcher::str() const {
  return "TODO";
}


/// Matchers holds type and number matchers
class Matchers {
 private:
  OpenTypeMatcher open_type_0_{0};
  OpenNumberMatcher open_number_0_{0};
  OpenNumberMatcher open_number_1_{1};
  bool_builder bool_builder_;
  f32_builder f32_builder_;
  i32_builder i32_builder_;
  u32_builder u32_builder_;
  vec2_builder vec2_builder_;
  vec3_builder vec3_builder_;
  vec4_builder vec4_builder_;
  vec_builder vec_builder_;
  mat_builder mat_builder_;
  ptr_builder ptr_builder_;
  array_builder array_builder_;
  sampler_builder sampler_builder_;
  sampler_comparison_builder sampler_comparison_builder_;
  texture_1d_builder texture_1d_builder_;
  texture_2d_builder texture_2d_builder_;
  texture_2d_array_builder texture_2d_array_builder_;
  texture_3d_builder texture_3d_builder_;
  texture_cube_builder texture_cube_builder_;
  texture_cube_array_builder texture_cube_array_builder_;
  texture_multisampled_2d_builder texture_multisampled_2d_builder_;
  texture_depth_2d_builder texture_depth_2d_builder_;
  texture_depth_2d_array_builder texture_depth_2d_array_builder_;
  texture_depth_cube_builder texture_depth_cube_builder_;
  texture_depth_cube_array_builder texture_depth_cube_array_builder_;
  texture_storage_1d_builder texture_storage_1d_builder_;
  texture_storage_2d_builder texture_storage_2d_builder_;
  texture_storage_2d_array_builder texture_storage_2d_array_builder_;
  texture_storage_3d_builder texture_storage_3d_builder_;
  texture_external_builder texture_external_builder_;
  fiu32_matcher fiu32_matcher_;
  iu32_matcher iu32_matcher_;
  scalar_matcher scalar_matcher_;
  f32_texel_format_matcher f32_texel_format_matcher_;
  i32_texel_format_matcher i32_texel_format_matcher_;
  u32_texel_format_matcher u32_texel_format_matcher_;
 public:

   /// Constructor
   Matchers();

   /// Destructor
   ~Matchers();

  /// The type matchers
  TypeMatcher const * const type[33] = {
    &open_type_0_,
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
  };

  /// The number matchers
  NumberMatcher const * const number[5] = {
    &open_number_0_,
    &open_number_1_,
    &f32_texel_format_matcher_,
    &i32_texel_format_matcher_,
    &u32_texel_format_matcher_,
  };
};

Matchers::Matchers() = default;
Matchers::~Matchers() = default;

/// ParameterInfo describes a parameter
struct ParameterInfo {
	// ParameterName const name;

	/// Pointer to a list of matcher indices that index on Matchers::type and
	/// Matchers::number. These indices are consumed by the matchers themselves.
	/// The first index is always a TypeMatcher.
	uint8_t const * const matcher_indices;
};

/// Index value used for open types / numbers that do not have a contraint
constexpr uint8_t kNoMatcher = 255;

/// OpenTypeInfo describes an open type
struct OpenTypeInfo {
	/// Name of the open type (e.g. 'T')
	const char* name;
	/// Optional open type matcher constraint.
	/// Either an index in Matchers::type, or kNoMatcher
	uint8_t const matcher_index;
};

/// OpenNumberInfo describes an open number
struct OpenNumberInfo {
	/// Name of the open number (e.g. 'N')
	const char* name;
};

/// OverloadInfo describes a single function overload
struct OverloadInfo {
  /// Total number of parameters for the overload
  uint8_t const num_parameters;
  /// Total number of open types for the overload
  uint8_t const num_open_types;
  /// Total number of open numbers for the overload
  uint8_t const num_open_numbers;
  /// Pointer to the first open type
  OpenTypeInfo const * const open_types;
  /// Pointer to the first open number
  OpenNumberInfo const * const open_numbers;
  /// Pointer to the first parameter
  ParameterInfo const * const parameters;
};

/// IntrinsicInfo describes an intrinsic function
struct IntrinsicInfo {
  /// Number of overloads of the intrinsic function
  uint8_t const num_overloads;
  /// Pointer to the start of the overloads for the function
  OverloadInfo const* const overloads;
};

constexpr uint8_t kMatcherIndices[] = {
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
    /* matcher_indices */ &kMatcherIndices[0],
  },
  { /* [1] */
    /* matcher_indices */ &kMatcherIndices[1],
  },
  { /* [2] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [3] */
    /* matcher_indices */ &kMatcherIndices[5],
  },
  { /* [4] */
    /* matcher_indices */ &kMatcherIndices[8],
  },
  { /* [5] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [6] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [7] */
    /* matcher_indices */ &kMatcherIndices[5],
  },
  { /* [8] */
    /* matcher_indices */ &kMatcherIndices[5],
  },
  { /* [9] */
    /* matcher_indices */ &kMatcherIndices[0],
  },
  { /* [10] */
    /* matcher_indices */ &kMatcherIndices[0],
  },
  { /* [11] */
    /* matcher_indices */ &kMatcherIndices[0],
  },
  { /* [12] */
    /* matcher_indices */ &kMatcherIndices[1],
  },
  { /* [13] */
    /* matcher_indices */ &kMatcherIndices[1],
  },
  { /* [14] */
    /* matcher_indices */ &kMatcherIndices[1],
  },
  { /* [15] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [16] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [17] */
    /* matcher_indices */ &kMatcherIndices[12],
  },
  { /* [18] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [19] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [20] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [21] */
    /* matcher_indices */ &kMatcherIndices[5],
  },
  { /* [22] */
    /* matcher_indices */ &kMatcherIndices[5],
  },
  { /* [23] */
    /* matcher_indices */ &kMatcherIndices[5],
  },
  { /* [24] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [25] */
    /* matcher_indices */ &kMatcherIndices[16],
  },
  { /* [26] */
    /* matcher_indices */ &kMatcherIndices[5],
  },
  { /* [27] */
    /* matcher_indices */ &kMatcherIndices[19],
  },
  { /* [28] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [29] */
    /* matcher_indices */ &kMatcherIndices[0],
  },
  { /* [30] */
    /* matcher_indices */ &kMatcherIndices[5],
  },
  { /* [31] */
    /* matcher_indices */ &kMatcherIndices[1],
  },
  { /* [32] */
    /* matcher_indices */ &kMatcherIndices[0],
  },
  { /* [33] */
    /* matcher_indices */ &kMatcherIndices[0],
  },
  { /* [34] */
    /* matcher_indices */ &kMatcherIndices[1],
  },
  { /* [35] */
    /* matcher_indices */ &kMatcherIndices[1],
  },
  { /* [36] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [37] */
    /* matcher_indices */ &kMatcherIndices[24],
  },
  { /* [38] */
    /* matcher_indices */ &kMatcherIndices[5],
  },
  { /* [39] */
    /* matcher_indices */ &kMatcherIndices[27],
  },
  { /* [40] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [41] */
    /* matcher_indices */ &kMatcherIndices[34],
  },
  { /* [42] */
    /* matcher_indices */ &kMatcherIndices[36],
  },
  { /* [43] */
    /* matcher_indices */ &kMatcherIndices[37],
  },
  { /* [44] */
    /* matcher_indices */ &kMatcherIndices[39],
  },
  { /* [45] */
    /* matcher_indices */ &kMatcherIndices[39],
  },
  { /* [46] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [47] */
    /* matcher_indices */ &kMatcherIndices[42],
  },
  { /* [48] */
    /* matcher_indices */ &kMatcherIndices[42],
  },
  { /* [49] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [50] */
    /* matcher_indices */ &kMatcherIndices[44],
  },
  { /* [51] */
    /* matcher_indices */ &kMatcherIndices[44],
  },
  { /* [52] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [53] */
    /* matcher_indices */ &kMatcherIndices[46],
  },
  { /* [54] */
    /* matcher_indices */ &kMatcherIndices[46],
  },
  { /* [55] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [56] */
    /* matcher_indices */ &kMatcherIndices[48],
  },
  { /* [57] */
    /* matcher_indices */ &kMatcherIndices[48],
  },
  { /* [58] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [59] */
    /* matcher_indices */ &kMatcherIndices[50],
  },
  { /* [60] */
    /* matcher_indices */ &kMatcherIndices[52],
  },
  { /* [61] */
    /* matcher_indices */ &kMatcherIndices[52],
  },
  { /* [62] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [63] */
    /* matcher_indices */ &kMatcherIndices[53],
  },
  { /* [64] */
    /* matcher_indices */ &kMatcherIndices[53],
  },
  { /* [65] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [66] */
    /* matcher_indices */ &kMatcherIndices[54],
  },
  { /* [67] */
    /* matcher_indices */ &kMatcherIndices[54],
  },
  { /* [68] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [69] */
    /* matcher_indices */ &kMatcherIndices[55],
  },
  { /* [70] */
    /* matcher_indices */ &kMatcherIndices[55],
  },
  { /* [71] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [72] */
    /* matcher_indices */ &kMatcherIndices[56],
  },
  { /* [73] */
    /* matcher_indices */ &kMatcherIndices[59],
  },
  { /* [74] */
    /* matcher_indices */ &kMatcherIndices[62],
  },
  { /* [75] */
    /* matcher_indices */ &kMatcherIndices[65],
  },
  { /* [76] */
    /* matcher_indices */ &kMatcherIndices[68],
  },
  { /* [77] */
    /* matcher_indices */ &kMatcherIndices[69],
  },
  { /* [78] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [79] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [80] */
    /* matcher_indices */ &kMatcherIndices[72],
  },
  { /* [81] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [82] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [83] */
    /* matcher_indices */ &kMatcherIndices[72],
  },
  { /* [84] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [85] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [86] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [87] */
    /* matcher_indices */ &kMatcherIndices[76],
  },
  { /* [88] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [89] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [90] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [91] */
    /* matcher_indices */ &kMatcherIndices[76],
  },
  { /* [92] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [93] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [94] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [95] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [96] */
    /* matcher_indices */ &kMatcherIndices[78],
  },
  { /* [97] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [98] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [99] */
    /* matcher_indices */ &kMatcherIndices[78],
  },
  { /* [100] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [101] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [102] */
    /* matcher_indices */ &kMatcherIndices[80],
  },
  { /* [103] */
    /* matcher_indices */ &kMatcherIndices[82],
  },
  { /* [104] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [105] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [106] */
    /* matcher_indices */ &kMatcherIndices[84],
  },
  { /* [107] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [108] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [109] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [110] */
    /* matcher_indices */ &kMatcherIndices[52],
  },
  { /* [111] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [112] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [113] */
    /* matcher_indices */ &kMatcherIndices[52],
  },
  { /* [114] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [115] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [116] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [117] */
    /* matcher_indices */ &kMatcherIndices[53],
  },
  { /* [118] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [119] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [120] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [121] */
    /* matcher_indices */ &kMatcherIndices[53],
  },
  { /* [122] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [123] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [124] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [125] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [126] */
    /* matcher_indices */ &kMatcherIndices[54],
  },
  { /* [127] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [128] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [129] */
    /* matcher_indices */ &kMatcherIndices[55],
  },
  { /* [130] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [131] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [132] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [133] */
    /* matcher_indices */ &kMatcherIndices[68],
  },
  { /* [134] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [135] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [136] */
    /* matcher_indices */ &kMatcherIndices[72],
  },
  { /* [137] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [138] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [139] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [140] */
    /* matcher_indices */ &kMatcherIndices[72],
  },
  { /* [141] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [142] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [143] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [144] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [145] */
    /* matcher_indices */ &kMatcherIndices[76],
  },
  { /* [146] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [147] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [148] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [149] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [150] */
    /* matcher_indices */ &kMatcherIndices[76],
  },
  { /* [151] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [152] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [153] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [154] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [155] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [156] */
    /* matcher_indices */ &kMatcherIndices[78],
  },
  { /* [157] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [158] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [159] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [160] */
    /* matcher_indices */ &kMatcherIndices[78],
  },
  { /* [161] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [162] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [163] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [164] */
    /* matcher_indices */ &kMatcherIndices[80],
  },
  { /* [165] */
    /* matcher_indices */ &kMatcherIndices[82],
  },
  { /* [166] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [167] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [168] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [169] */
    /* matcher_indices */ &kMatcherIndices[84],
  },
  { /* [170] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [171] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [172] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [173] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [174] */
    /* matcher_indices */ &kMatcherIndices[52],
  },
  { /* [175] */
    /* matcher_indices */ &kMatcherIndices[86],
  },
  { /* [176] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [177] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [178] */
    /* matcher_indices */ &kMatcherIndices[52],
  },
  { /* [179] */
    /* matcher_indices */ &kMatcherIndices[86],
  },
  { /* [180] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [181] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [182] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [183] */
    /* matcher_indices */ &kMatcherIndices[53],
  },
  { /* [184] */
    /* matcher_indices */ &kMatcherIndices[86],
  },
  { /* [185] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [186] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [187] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [188] */
    /* matcher_indices */ &kMatcherIndices[53],
  },
  { /* [189] */
    /* matcher_indices */ &kMatcherIndices[86],
  },
  { /* [190] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [191] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [192] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [193] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [194] */
    /* matcher_indices */ &kMatcherIndices[54],
  },
  { /* [195] */
    /* matcher_indices */ &kMatcherIndices[86],
  },
  { /* [196] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [197] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [198] */
    /* matcher_indices */ &kMatcherIndices[55],
  },
  { /* [199] */
    /* matcher_indices */ &kMatcherIndices[86],
  },
  { /* [200] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [201] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [202] */
    /* matcher_indices */ &kMatcherIndices[4],
  },
  { /* [203] */
    /* matcher_indices */ &kMatcherIndices[72],
  },
  { /* [204] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [205] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [206] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [207] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [208] */
    /* matcher_indices */ &kMatcherIndices[72],
  },
  { /* [209] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [210] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [211] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [212] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [213] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [214] */
    /* matcher_indices */ &kMatcherIndices[76],
  },
  { /* [215] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [216] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [217] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [218] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [219] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [220] */
    /* matcher_indices */ &kMatcherIndices[76],
  },
  { /* [221] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [222] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [223] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [224] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [225] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [226] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [227] */
    /* matcher_indices */ &kMatcherIndices[78],
  },
  { /* [228] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [229] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [230] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [231] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [232] */
    /* matcher_indices */ &kMatcherIndices[78],
  },
  { /* [233] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [234] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [235] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [236] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [237] */
    /* matcher_indices */ &kMatcherIndices[80],
  },
  { /* [238] */
    /* matcher_indices */ &kMatcherIndices[82],
  },
  { /* [239] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [240] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [241] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [242] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [243] */
    /* matcher_indices */ &kMatcherIndices[84],
  },
  { /* [244] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [245] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [246] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [247] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [248] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [249] */
    /* matcher_indices */ &kMatcherIndices[52],
  },
  { /* [250] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [251] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [252] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [253] */
    /* matcher_indices */ &kMatcherIndices[52],
  },
  { /* [254] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [255] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [256] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [257] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [258] */
    /* matcher_indices */ &kMatcherIndices[53],
  },
  { /* [259] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [260] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [261] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [262] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [263] */
    /* matcher_indices */ &kMatcherIndices[53],
  },
  { /* [264] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [265] */
    /* matcher_indices */ &kMatcherIndices[32],
  },
  { /* [266] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [267] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [268] */
    /* matcher_indices */ &kMatcherIndices[74],
  },
  { /* [269] */
    /* matcher_indices */ &kMatcherIndices[54],
  },
  { /* [270] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [271] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [272] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [273] */
    /* matcher_indices */ &kMatcherIndices[55],
  },
  { /* [274] */
    /* matcher_indices */ &kMatcherIndices[71],
  },
  { /* [275] */
    /* matcher_indices */ &kMatcherIndices[10],
  },
  { /* [276] */
    /* matcher_indices */ &kMatcherIndices[41],
  },
  { /* [277] */
    /* matcher_indices */ &kMatcherIndices[41],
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
