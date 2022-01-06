#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
};
struct buf2 {
  vec2 resolution;
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
} x_6;
layout (binding = 2) uniform buf2_1 {
  vec2 resolution;
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_10;

void main_1() {
  float f = 0.0f;
  float x_37 = x_6.x_GLF_uniform_float_values[1].el;
  float x_39 = x_8.resolution.x;
  float x_42 = x_6.x_GLF_uniform_float_values[2].el;
  float x_44 = x_8.resolution.x;
  float x_49 = x_8.resolution.y;
  f = (((x_37 * x_39) + (x_42 * round(x_44))) + x_49);
  float x_51 = f;
  float x_53 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_51 == x_53)) {
    int x_59 = x_10.x_GLF_uniform_int_values[0].el;
    int x_62 = x_10.x_GLF_uniform_int_values[1].el;
    int x_65 = x_10.x_GLF_uniform_int_values[1].el;
    int x_68 = x_10.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_59), float(x_62), float(x_65), float(x_68));
  } else {
    int x_72 = x_10.x_GLF_uniform_int_values[1].el;
    float x_73 = float(x_72);
    x_GLF_color = vec4(x_73, x_73, x_73, x_73);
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


