#version 310 es
precision mediump float;

vec4 color_out = vec4(0.0f, 0.0f, 0.0f, 0.0f);
float tint_symbol = 0.0f;

void main_1() {
  color_out = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  tint_symbol = 0.400000006f;
  return;
}

struct main_out {
  vec4 color_out_1;
  float tint_symbol_1;
};
struct tint_symbol_3 {
  vec4 color_out_1;
  float tint_symbol_1;
};

main_out tint_symbol_2_inner() {
  main_1();
  main_out tint_symbol_4 = main_out(color_out, tint_symbol);
  return tint_symbol_4;
}

tint_symbol_3 tint_symbol_2() {
  main_out inner_result = tint_symbol_2_inner();
  tint_symbol_3 wrapper_result = tint_symbol_3(vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f);
  wrapper_result.color_out_1 = inner_result.color_out_1;
  wrapper_result.tint_symbol_1 = inner_result.tint_symbol_1;
  return wrapper_result;
}
out vec4 color_out_1;
void main() {
  tint_symbol_3 outputs;
  outputs = tint_symbol_2();
  color_out_1 = outputs.color_out_1;
  gl_FragDepth = outputs.tint_symbol_1;
}


