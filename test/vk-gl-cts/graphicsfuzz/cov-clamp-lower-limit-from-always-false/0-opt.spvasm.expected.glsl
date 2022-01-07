#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_9;

void main_1() {
  float a = 0.0f;
  float b = 0.0f;
  a = 1.0f;
  float x_33 = x_7.x_GLF_uniform_float_values[1].el;
  b = clamp(x_33, (false ? a : 0.0f), 1.0f);
  float x_37 = b;
  float x_39 = x_7.x_GLF_uniform_float_values[1].el;
  if ((x_37 == x_39)) {
    float x_44 = b;
    float x_46 = x_7.x_GLF_uniform_float_values[0].el;
    int x_49 = x_9.x_GLF_uniform_int_values[0].el;
    int x_52 = x_9.x_GLF_uniform_int_values[0].el;
    int x_55 = x_9.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4((x_44 * x_46), float(x_49), float(x_52), float(x_55));
  } else {
    int x_59 = x_9.x_GLF_uniform_int_values[0].el;
    float x_60 = float(x_59);
    x_GLF_color = vec4(x_60, x_60, x_60, x_60);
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


