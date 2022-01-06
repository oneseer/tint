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

struct main_out {
  float x_1_1;
  float x_2_1;
  float x_3_1;
  float x_4_1;
  float x_5_1;
  float x_6_1;
};
struct tint_symbol_1 {
  float x_1_1;
  float x_2_1;
  float x_3_1;
  float x_4_1;
  float x_5_1;
  float x_6_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_1, x_2, x_3, x_4, x_5, x_6);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  wrapper_result.x_1_1 = inner_result.x_1_1;
  wrapper_result.x_2_1 = inner_result.x_2_1;
  wrapper_result.x_3_1 = inner_result.x_3_1;
  wrapper_result.x_4_1 = inner_result.x_4_1;
  wrapper_result.x_5_1 = inner_result.x_5_1;
  wrapper_result.x_6_1 = inner_result.x_6_1;
  return wrapper_result;
}
out float x_1_1;
out float x_2_1;
out float x_3_1;
out float x_4_1;
out float x_5_1;
out float x_6_1;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_1_1 = outputs.x_1_1;
  x_2_1 = outputs.x_2_1;
  x_3_1 = outputs.x_3_1;
  x_4_1 = outputs.x_4_1;
  x_5_1 = outputs.x_5_1;
  x_6_1 = outputs.x_6_1;
}


