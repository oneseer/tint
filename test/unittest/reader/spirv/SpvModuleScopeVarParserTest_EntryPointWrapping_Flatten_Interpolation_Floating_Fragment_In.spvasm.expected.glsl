#version 310 es
precision mediump float;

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

struct tint_symbol_2 {
  float x_1_param;
  float x_1_param_1;
  float x_1_param_2;
  float x_1_param_3;
  float x_1_param_4;
  float x_1_param_5;
};

void tint_symbol_inner(float x_1_param, float x_1_param_1, float x_1_param_2, float x_1_param_3, float x_1_param_4, float x_1_param_5) {
  x_1.field0 = x_1_param;
  x_1.field1 = x_1_param_1;
  x_1.field2 = x_1_param_2;
  x_1.field3 = x_1_param_3;
  x_1.field4 = x_1_param_4;
  x_1.field5 = x_1_param_5;
  main_1();
}

void tint_symbol(tint_symbol_2 tint_symbol_1) {
  tint_symbol_inner(tint_symbol_1.x_1_param, tint_symbol_1.x_1_param_1, tint_symbol_1.x_1_param_2, tint_symbol_1.x_1_param_3, tint_symbol_1.x_1_param_4, tint_symbol_1.x_1_param_5);
  return;
}
in float x_1_param;
in float x_1_param_1;
in float x_1_param_2;
in float x_1_param_3;
in float x_1_param_4;
in float x_1_param_5;
void main() {
  tint_symbol_2 inputs;
  inputs.x_1_param = x_1_param;
  inputs.x_1_param_1 = x_1_param_1;
  inputs.x_1_param_2 = x_1_param_2;
  inputs.x_1_param_3 = x_1_param_3;
  inputs.x_1_param_4 = x_1_param_4;
  inputs.x_1_param_5 = x_1_param_5;
  tint_symbol(inputs);
}


