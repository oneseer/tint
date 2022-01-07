#version 310 es
precision mediump float;

struct buf2 {
  float zero;
};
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

layout (binding = 2) uniform buf2_1 {
  float zero;
} x_6;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[1];
} x_8;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int x_32 = 0;
  float x_34 = x_6.zero;
  float x_36 = x_8.x_GLF_uniform_float_values[0].el;
  if ((x_34 < x_36)) {
    int x_42 = x_10.x_GLF_uniform_int_values[1].el;
    x_32 = x_42;
  } else {
    int x_44 = x_10.x_GLF_uniform_int_values[0].el;
    x_32 = x_44;
  }
  a = ~((x_32 | 1));
  int x_48 = a;
  int x_50 = x_10.x_GLF_uniform_int_values[0].el;
  if ((x_48 == ~(x_50))) {
    int x_57 = x_10.x_GLF_uniform_int_values[0].el;
    int x_60 = x_10.x_GLF_uniform_int_values[1].el;
    int x_63 = x_10.x_GLF_uniform_int_values[1].el;
    int x_66 = x_10.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_57), float(x_60), float(x_63), float(x_66));
  } else {
    int x_70 = x_10.x_GLF_uniform_int_values[1].el;
    float x_71 = float(x_70);
    x_GLF_color = vec4(x_71, x_71, x_71, x_71);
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


