#version 310 es
precision mediump float;

float x_1 = 0.0f;

void main_1() {
  return;
}

struct main_out {
  float x_1_1;
};
struct tint_symbol_1 {
  float x_1_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_1);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(0.0f);
  wrapper_result.x_1_1 = inner_result.x_1_1;
  return wrapper_result;
}
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  gl_FragDepth = outputs.x_1_1;
}


