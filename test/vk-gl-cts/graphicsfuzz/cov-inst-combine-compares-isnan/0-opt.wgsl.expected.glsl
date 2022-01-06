vk-gl-cts/graphicsfuzz/cov-inst-combine-compares-isnan/0-opt.wgsl:18:7 warning: use of deprecated intrinsic
  if (isNan((-(x_36)).x)) {
      ^^^^^

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_5;

void main_1() {
  int x_7 = x_5.x_GLF_uniform_int_values[0].el;
  int x_8 = x_5.x_GLF_uniform_int_values[1].el;
  int x_9 = x_5.x_GLF_uniform_int_values[1].el;
  int x_10 = x_5.x_GLF_uniform_int_values[0].el;
  x_GLF_color = vec4(float(x_7), float(x_8), float(x_9), float(x_10));
  if (isnan(-(x_GLF_color).x)) {
    int x_11 = x_5.x_GLF_uniform_int_values[0].el;
    float x_43 = float(x_11);
    x_GLF_color = vec4(x_43, x_43, x_43, x_43);
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_1 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_GLF_color);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


