#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
} x_8;

void main_1() {
  int i = 0;
  int x_32 = x_6.x_GLF_uniform_int_values[2].el;
  i = x_32;
  while (true) {
    if ((i >= 0)) {
    } else {
      break;
    }
    if (((i % 2) == 0)) {
      int x_47 = x_6.x_GLF_uniform_int_values[0].el;
      int x_50 = x_6.x_GLF_uniform_int_values[0].el;
      int x_53 = x_6.x_GLF_uniform_int_values[1].el;
      x_GLF_color = vec4(1.0f, float(x_47), float(x_50), float(x_53));
    } else {
      float x_57 = x_8.x_GLF_uniform_float_values[0].el;
      x_GLF_color = vec4(x_57, x_57, x_57, x_57);
    }
    i = (i - 1);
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


