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

struct main_out {
  float x_1_1;
  float x_1_2;
  float x_1_3;
  float x_1_4;
  float x_1_5;
  float x_1_6;
};
struct tint_symbol_1 {
  float x_1_1;
  float x_1_2;
  float x_1_3;
  float x_1_4;
  float x_1_5;
  float x_1_6;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_1.field0, x_1.field1, x_1.field2, x_1.field3, x_1.field4, x_1.field5);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  wrapper_result.x_1_1 = inner_result.x_1_1;
  wrapper_result.x_1_2 = inner_result.x_1_2;
  wrapper_result.x_1_3 = inner_result.x_1_3;
  wrapper_result.x_1_4 = inner_result.x_1_4;
  wrapper_result.x_1_5 = inner_result.x_1_5;
  wrapper_result.x_1_6 = inner_result.x_1_6;
  return wrapper_result;
}
out float x_1_1;
out float x_1_2;
out float x_1_3;
out float x_1_4;
out float x_1_5;
out float x_1_6;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_1_1 = outputs.x_1_1;
  x_1_2 = outputs.x_1_2;
  x_1_3 = outputs.x_1_3;
  x_1_4 = outputs.x_1_4;
  x_1_5 = outputs.x_1_5;
  x_1_6 = outputs.x_1_6;
}


