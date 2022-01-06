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
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_7;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f = 0.0f;
  float arr[10] = float[10](0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  f = 2.0f;
  float x_37 = x_7.x_GLF_uniform_float_values[0].el;
  float x_39 = x_7.x_GLF_uniform_float_values[0].el;
  float x_41 = x_7.x_GLF_uniform_float_values[0].el;
  float x_43 = x_7.x_GLF_uniform_float_values[0].el;
  float x_45 = x_7.x_GLF_uniform_float_values[0].el;
  float x_47 = x_7.x_GLF_uniform_float_values[0].el;
  float x_49 = x_7.x_GLF_uniform_float_values[0].el;
  float x_50 = f;
  float x_52 = x_7.x_GLF_uniform_float_values[1].el;
  float x_55 = x_7.x_GLF_uniform_float_values[0].el;
  float x_57 = x_7.x_GLF_uniform_float_values[0].el;
  float tint_symbol_2[10] = float[10](x_37, x_39, x_41, x_43, x_45, x_47, x_49, pow(x_50, x_52), x_55, x_57);
  arr = tint_symbol_2;
  int x_60 = x_9.x_GLF_uniform_int_values[0].el;
  float x_62 = arr[x_60];
  int x_65 = x_9.x_GLF_uniform_int_values[3].el;
  if ((int(x_62) == x_65)) {
    int x_71 = x_9.x_GLF_uniform_int_values[1].el;
    int x_74 = x_9.x_GLF_uniform_int_values[2].el;
    int x_77 = x_9.x_GLF_uniform_int_values[2].el;
    int x_80 = x_9.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_71), float(x_74), float(x_77), float(x_80));
  } else {
    int x_84 = x_9.x_GLF_uniform_int_values[2].el;
    float x_85 = float(x_84);
    x_GLF_color = vec4(x_85, x_85, x_85, x_85);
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
  main_out tint_symbol_3 = main_out(x_GLF_color);
  return tint_symbol_3;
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


