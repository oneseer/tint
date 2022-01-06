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
  vec4 color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  float x_29 = x_6.x_GLF_uniform_float_values[0].el;
  float x_31 = x_6.x_GLF_uniform_float_values[0].el;
  float x_33 = x_6.x_GLF_uniform_float_values[0].el;
  float x_35 = x_6.x_GLF_uniform_float_values[1].el;
  color = vec4(x_29, x_31, x_33, x_35);
  int x_38 = x_8.x_GLF_uniform_int_values[1].el;
  switch(((1 | x_38) ^ 1)) {
    case 0: {
      int x_44 = x_8.x_GLF_uniform_int_values[0].el;
      float x_46 = x_6.x_GLF_uniform_float_values[1].el;
      color[x_44] = x_46;
      break;
    }
    default: {
      break;
    }
  }
  x_GLF_color = color;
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


