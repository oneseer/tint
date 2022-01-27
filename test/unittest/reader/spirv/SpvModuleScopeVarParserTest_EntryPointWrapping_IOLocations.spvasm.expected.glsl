SKIP: FAILED

#version 310 es
precision mediump float;

layout(location = 0) flat in uint x_1_param_1;
layout(location = 30) flat in uint x_3_param_1;
layout(location = 0) flat out uint x_2_1_1;
layout(location = 6) flat out uint x_4_1_1;
uint x_1 = 0u;
uint x_2 = 0u;
uint x_3 = 0u;
uint x_4 = 0u;
void main_1() {
  return;
}

struct main_out {
  uint x_2_1;
  uint x_4_1;
};

main_out tint_symbol(uint x_1_param, uint x_3_param) {
  x_1 = x_1_param;
  x_3 = x_3_param;
  main_1();
  main_out tint_symbol_1 = main_out(x_2, x_4);
  return tint_symbol_1;
}

void main() {
  main_out inner_result = tint_symbol(x_1_param_1, x_3_param_1);
  x_2_1_1 = inner_result.x_2_1;
  x_4_1_1 = inner_result.x_4_1;
  return;
}
Error parsing GLSL shader:
ERROR: 0:6: 'flat/smooth/noperspective' : can't use interpolation qualifier on a fragment output 
ERROR: 0:6: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



