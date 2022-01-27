SKIP: FAILED

#version 310 es
precision mediump float;

layout(location = 1) out float x_1_1_1;
layout(location = 2) centroid out float x_2_1_1;
layout(location = 3) out float x_3_1_1;
layout(location = 4) out float x_4_1_1;
layout(location = 5) centroid out float x_5_1_1;
layout(location = 6) out float x_6_1_1;
float x_1 = 0.0f;
float x_2 = 0.0f;
float x_3 = 0.0f;
float x_4 = 0.0f;
float x_5 = 0.0f;
float x_6 = 0.0f;
void main_1() {
  return;
}

struct main_out {
  float x_1_1;
  float x_2_1;
  float x_3_1;
  float x_4_1;
  float x_5_1;
  float x_6_1;
};

main_out tint_symbol() {
  main_1();
  main_out tint_symbol_1 = main_out(x_1, x_2, x_3, x_4, x_5, x_6);
  return tint_symbol_1;
}

void main() {
  main_out inner_result = tint_symbol();
  x_1_1_1 = inner_result.x_1_1;
  x_2_1_1 = inner_result.x_2_1;
  x_3_1_1 = inner_result.x_3_1;
  x_4_1_1 = inner_result.x_4_1;
  x_5_1_1 = inner_result.x_5_1;
  x_6_1_1 = inner_result.x_6_1;
  return;
}
Error parsing GLSL shader:
ERROR: 0:5: 'centroid/sample/patch' : can't use auxiliary qualifier on a fragment output 
ERROR: 0:5: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



