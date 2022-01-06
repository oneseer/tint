#version 310 es
precision mediump float;

vec4 outColor = vec4(0.0f, 0.0f, 0.0f, 0.0f);
float tint_symbol = 0.0f;
vec4 tint_symbol_1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  outColor = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  float x_20 = tint_symbol_1.z;
  tint_symbol = x_20;
  return;
}

struct main_out {
  vec4 outColor_1;
  float tint_symbol_2;
};
struct tint_symbol_6 {
  vec4 tint_symbol_4;
};
struct tint_symbol_7 {
  vec4 outColor_1;
  float tint_symbol_2;
};

main_out tint_symbol_3_inner(vec4 tint_symbol_4) {
  tint_symbol_1 = tint_symbol_4;
  main_1();
  main_out tint_symbol_8 = main_out(outColor, tint_symbol);
  return tint_symbol_8;
}

tint_symbol_7 tint_symbol_3(tint_symbol_6 tint_symbol_5) {
  main_out inner_result = tint_symbol_3_inner(tint_symbol_5.tint_symbol_4);
  tint_symbol_7 wrapper_result = tint_symbol_7(vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f);
  wrapper_result.outColor_1 = inner_result.outColor_1;
  wrapper_result.tint_symbol_2 = inner_result.tint_symbol_2;
  return wrapper_result;
}
out vec4 outColor_1;
void main() {
  tint_symbol_6 inputs;
  inputs.tint_symbol_4 = gl_FragCoord;
  tint_symbol_7 outputs;
  outputs = tint_symbol_3(inputs);
  outColor_1 = outputs.outColor_1;
  gl_FragDepth = outputs.tint_symbol_2;
}


