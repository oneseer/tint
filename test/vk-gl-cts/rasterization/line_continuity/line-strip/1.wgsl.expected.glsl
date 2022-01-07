#version 310 es
precision mediump float;

vec4 color_out = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform highp sampler2D tint_symbol;
vec4 tint_symbol_1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 x_19 = tint_symbol_1;
  vec4 x_22 = texelFetch(tint_symbol, ivec2(vec2(x_19.x, x_19.y)), 0);
  color_out = x_22;
  return;
}

struct main_out {
  vec4 color_out_1;
};
struct tint_symbol_5 {
  vec4 tint_symbol_3;
};
struct tint_symbol_6 {
  vec4 color_out_1;
};

main_out tint_symbol_2_inner(vec4 tint_symbol_3) {
  tint_symbol_1 = tint_symbol_3;
  main_1();
  main_out tint_symbol_7 = main_out(color_out);
  return tint_symbol_7;
}

tint_symbol_6 tint_symbol_2(tint_symbol_5 tint_symbol_4) {
  main_out inner_result = tint_symbol_2_inner(tint_symbol_4.tint_symbol_3);
  tint_symbol_6 wrapper_result = tint_symbol_6(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.color_out_1 = inner_result.color_out_1;
  return wrapper_result;
}
out vec4 color_out_1;
void main() {
  tint_symbol_5 inputs;
  inputs.tint_symbol_3 = gl_FragCoord;
  tint_symbol_6 outputs;
  outputs = tint_symbol_2(inputs);
  color_out_1 = outputs.color_out_1;
}


