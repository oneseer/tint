#version 310 es
precision mediump float;

float x_1[3] = float[3](0.0f, 0.0f, 0.0f);
vec4 x_2 = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  return;
}

struct main_out {
  float x_1_1;
  float x_1_2;
  float x_1_3;
  vec4 x_2_1;
};
struct tint_symbol_1 {
  float x_1_1;
  float x_1_2;
  float x_1_3;
  vec4 x_2_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_1[0], x_1[1], x_1[2], x_2);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(0.0f, 0.0f, 0.0f, vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_1_1 = inner_result.x_1_1;
  wrapper_result.x_1_2 = inner_result.x_1_2;
  wrapper_result.x_1_3 = inner_result.x_1_3;
  wrapper_result.x_2_1 = inner_result.x_2_1;
  return wrapper_result;
}
out float x_1_1;
out float x_1_2;
out float x_1_3;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_1_1 = outputs.x_1_1;
  x_1_2 = outputs.x_1_2;
  x_1_3 = outputs.x_1_3;
  gl_Position = outputs.x_2_1;
  gl_Position.y = -gl_Position.y;
}


