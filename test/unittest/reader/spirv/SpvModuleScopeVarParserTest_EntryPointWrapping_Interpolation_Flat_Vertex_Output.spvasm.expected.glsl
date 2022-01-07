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
  uint x_1_1;
  uvec2 x_2_1;
  int x_3_1;
  ivec2 x_4_1;
  float x_5_1;
  vec2 x_6_1;
  vec4 x_8_1;
};
struct tint_symbol_1 {
  uint x_1_1;
  uvec2 x_2_1;
  int x_3_1;
  ivec2 x_4_1;
  float x_5_1;
  vec2 x_6_1;
  vec4 x_8_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_1, x_2, x_3, x_4, x_5, x_6, x_8);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(0u, uvec2(0u, 0u), 0, ivec2(0, 0), 0.0f, vec2(0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_1_1 = inner_result.x_1_1;
  wrapper_result.x_2_1 = inner_result.x_2_1;
  wrapper_result.x_3_1 = inner_result.x_3_1;
  wrapper_result.x_4_1 = inner_result.x_4_1;
  wrapper_result.x_5_1 = inner_result.x_5_1;
  wrapper_result.x_6_1 = inner_result.x_6_1;
  wrapper_result.x_8_1 = inner_result.x_8_1;
  return wrapper_result;
}
out uint x_1_1;
out uvec2 x_2_1;
out int x_3_1;
out ivec2 x_4_1;
out float x_5_1;
out vec2 x_6_1;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_1_1 = outputs.x_1_1;
  x_2_1 = outputs.x_2_1;
  x_3_1 = outputs.x_3_1;
  x_4_1 = outputs.x_4_1;
  x_5_1 = outputs.x_5_1;
  x_6_1 = outputs.x_6_1;
  gl_Position = outputs.x_8_1;
  gl_Position.y = -gl_Position.y;
}


