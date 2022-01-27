SKIP: FAILED

#version 310 es
precision mediump float;

layout(location = 1) out float x_1_1_1;
layout(location = 2) centroid out float x_1_2_1;
layout(location = 3) out float x_1_3_1;
layout(location = 4) out float x_1_4_1;
layout(location = 5) centroid out float x_1_5_1;
layout(location = 6) out float x_1_6_1;
struct S {
  float field0;
  float field1;
  float field2;
  float field3;
  float field4;
  float field5;
};

S x_1 = S(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
void main_1() {
  return;
}

struct main_out {
  float x_1_1;
  float x_1_2;
  float x_1_3;
  float x_1_4;
  float x_1_5;
  float x_1_6;
};

main_out tint_symbol() {
  main_1();
  main_out tint_symbol_1 = main_out(x_1.field0, x_1.field1, x_1.field2, x_1.field3, x_1.field4, x_1.field5);
  return tint_symbol_1;
}

void main() {
  main_out inner_result = tint_symbol();
  x_1_1_1 = inner_result.x_1_1;
  x_1_2_1 = inner_result.x_1_2;
  x_1_3_1 = inner_result.x_1_3;
  x_1_4_1 = inner_result.x_1_4;
  x_1_5_1 = inner_result.x_1_5;
  x_1_6_1 = inner_result.x_1_6;
  return;
}
Error parsing GLSL shader:
ERROR: 0:5: 'centroid/sample/patch' : can't use auxiliary qualifier on a fragment output 
ERROR: 0:5: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



