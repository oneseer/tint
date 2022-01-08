#version 310 es
precision mediump float;

ivec3 x_1 = ivec3(0, 0, 0);

void main_1() {
  ivec3 x_2 = x_1;
  return;
}

struct tint_symbol_2 {
  uvec3 x_1_param;
};

void tint_symbol_inner(uvec3 x_1_param) {
  x_1 = ivec3(x_1_param);
  main_1();
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol(tint_symbol_2 tint_symbol_1) {
  tint_symbol_inner(tint_symbol_1.x_1_param);
  return;
}
void main() {
  tint_symbol_2 inputs;
  inputs.x_1_param = gl_GlobalInvocationID;
  tint_symbol(inputs);
}


