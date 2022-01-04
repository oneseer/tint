#version 310 es
precision mediump float;

struct block0 {
  vec4 in_color;
};

vec4 position = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 frag_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 1) uniform block0_1 {
  vec4 in_color;
} x_8;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  tint_symbol = position;
  vec4 x_27 = x_8.in_color;
  frag_color = x_27;
  return;
}

struct main_out {
  vec4 tint_symbol;
  vec4 frag_color_1;
};
struct tint_symbol_3 {
  vec4 position_param;
};
struct tint_symbol_4 {
  vec4 frag_color_1;
  vec4 tint_symbol;
};

main_out tint_symbol_1_inner(vec4 position_param) {
  position = position_param;
  main_1();
  main_out tint_symbol_5 = main_out(tint_symbol, frag_color);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.position_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.tint_symbol = inner_result.tint_symbol;
  wrapper_result.frag_color_1 = inner_result.frag_color_1;
  return wrapper_result;
}
in vec4 position_param;
out vec4 frag_color_1;
void main() {
  tint_symbol_3 inputs;
  inputs.position_param = position_param;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  frag_color_1 = outputs.frag_color_1;
  gl_Position = outputs.tint_symbol;
  gl_Position.y = -gl_Position.y;
}


