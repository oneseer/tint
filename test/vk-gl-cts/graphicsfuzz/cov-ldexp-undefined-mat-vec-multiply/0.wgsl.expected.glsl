#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_6;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec2 v1 = vec2(0.0f, 0.0f);
  float x_35 = x_6.x_GLF_uniform_float_values[0].el;
  v1 = vec2(x_35, x_35);
  int x_38 = x_8.x_GLF_uniform_int_values[0].el;
  float x_40 = v1.y;
  v1[x_38] = ldexp(x_40, -256);
  if (((v1 * mat2(vec2(x_35, 0.0f), vec2(0.0f, x_35))).x == x_35)) {
    float x_53 = float(x_38);
    int x_55 = x_8.x_GLF_uniform_int_values[1].el;
    float x_56 = float(x_55);
    x_GLF_color = vec4(x_53, x_56, x_56, x_53);
  } else {
    int x_59 = x_8.x_GLF_uniform_int_values[1].el;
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


