#version 310 es
precision mediump float;

uint x_1 = 0u;
uvec2 x_2 = uvec2(0u, 0u);
int x_3 = 0;
ivec2 x_4 = ivec2(0, 0);
float x_5 = 0.0f;
vec2 x_6 = vec2(0.0f, 0.0f);
vec4 x_8 = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  return;
}

struct main_out {
  vec4 x_8_1;
};
struct tint_symbol_2 {
  uint x_1_param;
  uvec2 x_2_param;
  int x_3_param;
  ivec2 x_4_param;
  float x_5_param;
  vec2 x_6_param;
};
struct tint_symbol_3 {
  vec4 x_8_1;
};

main_out tint_symbol_inner(uint x_1_param, uvec2 x_2_param, int x_3_param, ivec2 x_4_param, float x_5_param, vec2 x_6_param) {
  x_1 = x_1_param;
  x_2 = x_2_param;
  x_3 = x_3_param;
  x_4 = x_4_param;
  x_5 = x_5_param;
  x_6 = x_6_param;
  main_1();
  main_out tint_symbol_4 = main_out(x_8);
  return tint_symbol_4;
}

tint_symbol_3 tint_symbol(tint_symbol_2 tint_symbol_1) {
  main_out inner_result = tint_symbol_inner(tint_symbol_1.x_1_param, tint_symbol_1.x_2_param, tint_symbol_1.x_3_param, tint_symbol_1.x_4_param, tint_symbol_1.x_5_param, tint_symbol_1.x_6_param);
  tint_symbol_3 wrapper_result = tint_symbol_3(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_8_1 = inner_result.x_8_1;
  return wrapper_result;
}
in uint x_1_param;
in uvec2 x_2_param;
in int x_3_param;
in ivec2 x_4_param;
in float x_5_param;
in vec2 x_6_param;
void main() {
  tint_symbol_2 inputs;
  inputs.x_1_param = x_1_param;
  inputs.x_2_param = x_2_param;
  inputs.x_3_param = x_3_param;
  inputs.x_4_param = x_4_param;
  inputs.x_5_param = x_5_param;
  inputs.x_6_param = x_6_param;
  tint_symbol_3 outputs;
  outputs = tint_symbol(inputs);
  gl_Position = outputs.x_8_1;
  gl_Position.y = -gl_Position.y;
}


