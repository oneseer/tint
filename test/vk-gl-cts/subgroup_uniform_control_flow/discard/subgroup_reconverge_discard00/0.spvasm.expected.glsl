#version 310 es
precision mediump float;

vec3 position = vec3(0.0f, 0.0f, 0.0f);
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec3 x_21 = position;
  tint_symbol = vec4(x_21.x, x_21.y, x_21.z, 1.0f);
  return;
}

struct main_out {
  vec4 tint_symbol;
};
struct tint_symbol_3 {
  vec3 position_param;
};
struct tint_symbol_4 {
  vec4 tint_symbol;
};

main_out tint_symbol_1_inner(vec3 position_param) {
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
in vec3 position_param;
void main() {
  tint_symbol_3 inputs;
  inputs.position_param = position_param;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  gl_Position = outputs.tint_symbol;
  gl_Position.y = -gl_Position.y;
}


