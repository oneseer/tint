#version 310 es
precision mediump float;

vec4 x_2 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
float x_900 = 0.0f;

void main_1() {
  x_900 = 1.0f;
  return;
}

struct main_out {
  vec4 x_2_1;
};
struct tint_symbol_1 {
  vec4 x_2_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_2);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_2_1 = inner_result.x_2_1;
  return wrapper_result;
}
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  gl_Position = outputs.x_2_1;
  gl_Position.y = -gl_Position.y;
}


