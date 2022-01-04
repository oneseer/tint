#version 310 es
precision mediump float;

struct tint_padded_array_element {
  uint el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_uint_values[2];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf2 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};
struct tint_padded_array_element_2 {
  int el;
};
struct buf0 {
  tint_padded_array_element_2 x_GLF_uniform_int_values[2];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_uint_values[2];
} x_6;
layout (binding = 2) uniform buf2_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_2 x_GLF_uniform_int_values[2];
} x_12;

void main_1() {
  uint a = 0u;
  float b = 0.0f;
  uint c = 0u;
  uint x_38 = x_6.x_GLF_uniform_uint_values[0].el;
  float x_40 = x_8.x_GLF_uniform_float_values[0].el;
  a = (x_38 >> uint(x_40));
  b = float(a);
  c = uint(b);
  uint x_47 = c;
  uint x_49 = x_6.x_GLF_uniform_uint_values[0].el;
  if ((x_47 == x_49)) {
    int x_55 = x_12.x_GLF_uniform_int_values[0].el;
    int x_58 = x_12.x_GLF_uniform_int_values[1].el;
    int x_61 = x_12.x_GLF_uniform_int_values[1].el;
    int x_64 = x_12.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_55), float(x_58), float(x_61), float(x_64));
  } else {
    float x_67 = b;
    x_GLF_color = vec4(x_67, x_67, x_67, x_67);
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


