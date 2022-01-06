#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[1];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[1];
} x_5;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_7;

void main_1() {
  float x_29 = x_5.x_GLF_uniform_float_values[0].el;
  float x_32 = x_5.x_GLF_uniform_float_values[0].el;
  if ((ldexp(x_29, 10000) == x_32)) {
    int x_38 = x_7.x_GLF_uniform_int_values[1].el;
    int x_41 = x_7.x_GLF_uniform_int_values[0].el;
    int x_44 = x_7.x_GLF_uniform_int_values[0].el;
    int x_47 = x_7.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_38), float(x_41), float(x_44), float(x_47));
  } else {
    int x_51 = x_7.x_GLF_uniform_int_values[1].el;
    int x_54 = x_7.x_GLF_uniform_int_values[0].el;
    int x_57 = x_7.x_GLF_uniform_int_values[0].el;
    int x_60 = x_7.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_51), float(x_54), float(x_57), float(x_60));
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


