#version 310 es
precision mediump float;

vec4 outColor = vec4(0.0f, 0.0f, 0.0f, 0.0f);
float tint_symbol = 0.0f;

void main_1() {
  outColor = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  tint_symbol = 0.699999988f;
  return;
}

struct main_out {
  vec4 outColor_1;
  float tint_symbol_1;
};
struct tint_symbol_3 {
  vec4 outColor_1;
  float tint_symbol_1;
};

main_out tint_symbol_2_inner() {
  main_1();
  main_out tint_symbol_4 = main_out(outColor, tint_symbol);
  return tint_symbol_4;
}

tint_symbol_3 tint_symbol_2() {
  main_out inner_result = tint_symbol_2_inner();
  tint_symbol_3 wrapper_result = tint_symbol_3(vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f);
  wrapper_result.outColor_1 = inner_result.outColor_1;
  wrapper_result.tint_symbol_1 = inner_result.tint_symbol_1;
  return wrapper_result;
}
out vec4 outColor_1;
void main() {
  tint_symbol_3 outputs;
  outputs = tint_symbol_2();
  outColor_1 = outputs.outColor_1;
  gl_FragDepth = outputs.tint_symbol_1;
}


