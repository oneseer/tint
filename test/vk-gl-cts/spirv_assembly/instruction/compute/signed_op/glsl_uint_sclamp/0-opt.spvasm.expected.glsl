SKIP: FAILED

#version 310 es
precision mediump float;

struct S {
  uint field0[0];
};

uvec3 x_3 = uvec3(0u, 0u, 0u);
S x_6;
S x_7;
S x_8;
S x_9;

void main_1() {
  uint x_23 = x_3.x;
  uint x_25 = x_6.field0[x_23];
  uint x_27 = x_7.field0[x_23];
  uint x_29 = x_8.field0[x_23];
  x_9.field0[x_23] = asuint(clamp(asint(x_25), asint(x_27), asint(x_29)));
  return;
}

struct tint_symbol_2 {
  uvec3 x_3_param;
};

void tint_symbol_inner(uvec3 x_3_param) {
  x_3 = x_3_param;
  main_1();
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol(tint_symbol_2 tint_symbol_1) {
  tint_symbol_inner(tint_symbol_1.x_3_param);
  return;
}
void main() {
  tint_symbol_2 inputs;
  inputs.x_3_param = gl_GlobalInvocationID;
  tint_symbol(inputs);
}


Error parsing GLSL shader:
ERROR: 0:5: '' : array size must be a positive integer
ERROR: 0:5: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



