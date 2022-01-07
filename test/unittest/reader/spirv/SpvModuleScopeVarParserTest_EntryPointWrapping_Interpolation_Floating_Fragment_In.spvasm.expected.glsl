#version 310 es
precision mediump float;

float x_1 = 0.0f;
float x_2 = 0.0f;
float x_3 = 0.0f;
float x_4 = 0.0f;
float x_5 = 0.0f;
float x_6 = 0.0f;

void main_1() {
  return;
}

struct tint_symbol_2 {
  float x_1_param;
  float x_2_param;
  float x_3_param;
  float x_4_param;
  float x_5_param;
  float x_6_param;
};

void tint_symbol_inner(float x_1_param, float x_2_param, float x_3_param, float x_4_param, float x_5_param, float x_6_param) {
  x_1 = x_1_param;
  x_2 = x_2_param;
  x_3 = x_3_param;
  x_4 = x_4_param;
  x_5 = x_5_param;
  x_6 = x_6_param;
  main_1();
}

void tint_symbol(tint_symbol_2 tint_symbol_1) {
  tint_symbol_inner(tint_symbol_1.x_1_param, tint_symbol_1.x_2_param, tint_symbol_1.x_3_param, tint_symbol_1.x_4_param, tint_symbol_1.x_5_param, tint_symbol_1.x_6_param);
  return;
}
in float x_1_param;
in float x_2_param;
in float x_3_param;
in float x_4_param;
in float x_5_param;
in float x_6_param;
void main() {
  tint_symbol_2 inputs;
  inputs.x_1_param = x_1_param;
  inputs.x_2_param = x_2_param;
  inputs.x_3_param = x_3_param;
  inputs.x_4_param = x_4_param;
  inputs.x_5_param = x_5_param;
  inputs.x_6_param = x_6_param;
  tint_symbol(inputs);
}


