#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_6;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float a = 0.0f;
  int x_31 = x_6.x_GLF_uniform_int_values[0].el;
  int x_34 = x_6.x_GLF_uniform_int_values[1].el;
  int x_38 = x_6.x_GLF_uniform_int_values[0].el;
  a = vec2(float(x_31), float(x_34))[(x_38 | 1)];
  float x_41 = a;
  float x_43 = x_8.x_GLF_uniform_float_values[0].el;
  if ((x_41 == x_43)) {
    float x_48 = a;
    int x_50 = x_6.x_GLF_uniform_int_values[0].el;
    int x_53 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(x_48, float(x_50), float(x_53), a);
  } else {
    float x_57 = a;
    x_GLF_color = vec4(x_57, x_57, x_57, x_57);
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


