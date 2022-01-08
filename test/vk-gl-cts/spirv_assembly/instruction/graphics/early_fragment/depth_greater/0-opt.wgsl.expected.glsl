#version 310 es
precision mediump float;

vec4 position = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 x_22 = position;
  vec2 x_23 = vec2(x_22.x, x_22.y);
  tint_symbol = vec4(x_23.x, x_23.y, 0.600000024f, 1.0f);
  return;
}

struct main_out {
  vec4 tint_symbol;
};
struct tint_symbol_3 {
  vec4 position_param;
};
struct tint_symbol_4 {
  vec4 tint_symbol;
};

main_out tint_symbol_1_inner(vec4 position_param) {
  position = position_param;
  main_1();
  main_out tint_symbol_5 = main_out(tint_symbol);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.position_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.tint_symbol = inner_result.tint_symbol;
  return wrapper_result;
}
in vec4 position_param;
void main() {
  tint_symbol_3 inputs;
  inputs.position_param = position_param;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  gl_Position = outputs.tint_symbol;
  gl_Position.y = -gl_Position.y;
}


