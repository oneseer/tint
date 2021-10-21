SKIP: FAILED

#version 310 es
precision mediump float;

struct UBO {
  int dynamic_idx;
};

uniform UBO ubo;

struct S {
  int data[64];
};
struct Result {
  int tint_symbol;
};

Result result;
groupshared S s;

struct tint_symbol_2 {
  uint local_invocation_index;
};

void f_inner(uint local_invocation_index) {
  {
    for(uint idx = local_invocation_index; (idx < 64u); idx = (idx + 1u)) {
      uint i = idx;
      s.data[i] = 0;
    }
  }
  GroupMemoryBarrierWithGroupSync();
  s.data[ubo.dynamic_idx] = 1;
  result.tint_symbol = s.data[3];
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void f(tint_symbol_2 tint_symbol_1) {
  f_inner(tint_symbol_1.local_invocation_index);
  return;
}
void main() {
  tint_symbol_2 inputs;
  inputs.local_invocation_index = uint(gl_LocalInvocationIndex);
  f(inputs);
}


Error parsing GLSL shader:
ERROR: 0:18: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



