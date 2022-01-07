#version 310 es
precision mediump float;

float x_1[3] = float[3](0.0f, 0.0f, 0.0f);
vec4 x_2 = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  return;
}

struct main_out {
  vec4 x_2_1;
};
struct tint_symbol_2 {
  float x_1_param;
  float x_1_param_1;
  float x_1_param_2;
};
struct tint_symbol_3 {
  vec4 x_2_1;
};

main_out tint_symbol_inner(float x_1_param, float x_1_param_1, float x_1_param_2) {
  x_1[0] = x_1_param;
  x_1[1] = x_1_param_1;
  x_1[2] = x_1_param_2;
  main_1();
  main_out tint_symbol_4 = main_out(x_2);
  return tint_symbol_4;
}

tint_symbol_3 tint_symbol(tint_symbol_2 tint_symbol_1) {
  main_out inner_result = tint_symbol_inner(tint_symbol_1.x_1_param, tint_symbol_1.x_1_param_1, tint_symbol_1.x_1_param_2);
  tint_symbol_3 wrapper_result = tint_symbol_3(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_2_1 = inner_result.x_2_1;
  return wrapper_result;
}
in float x_1_param;
in float x_1_param_1;
in float x_1_param_2;
void main() {
  tint_symbol_2 inputs;
  inputs.x_1_param = x_1_param;
  inputs.x_1_param_1 = x_1_param_1;
  inputs.x_1_param_2 = x_1_param_2;
  tint_symbol_3 outputs;
  outputs = tint_symbol(inputs);
  gl_Position = outputs.x_2_1;
  gl_Position.y = -gl_Position.y;
}


