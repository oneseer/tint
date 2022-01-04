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
  tint_padded_array_element_1 x_GLF_uniform_float_values[3];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
} x_6;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[3];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int numbers[3] = int[3](0, 0, 0);
  vec2 a = vec2(0.0f, 0.0f);
  float b = 0.0f;
  int x_38 = x_6.x_GLF_uniform_int_values[0].el;
  int x_40 = x_6.x_GLF_uniform_int_values[0].el;
  numbers[x_38] = x_40;
  int x_43 = x_6.x_GLF_uniform_int_values[1].el;
  int x_45 = x_6.x_GLF_uniform_int_values[1].el;
  numbers[x_43] = x_45;
  int x_48 = x_6.x_GLF_uniform_int_values[2].el;
  int x_50 = x_6.x_GLF_uniform_int_values[2].el;
  numbers[x_48] = x_50;
  int x_53 = x_6.x_GLF_uniform_int_values[0].el;
  float x_56 = x_9.x_GLF_uniform_float_values[2].el;
  int x_60 = numbers[((0.0f < x_56) ? 1 : 2)];
  a = vec2(float(x_53), float(x_60));
  vec2 x_63 = a;
  float x_65 = x_9.x_GLF_uniform_float_values[1].el;
  float x_67 = x_9.x_GLF_uniform_float_values[1].el;
  b = dot(x_63, vec2(x_65, x_67));
  float x_70 = b;
  float x_72 = x_9.x_GLF_uniform_float_values[0].el;
  if ((x_70 == x_72)) {
    int x_78 = x_6.x_GLF_uniform_int_values[1].el;
    int x_81 = x_6.x_GLF_uniform_int_values[0].el;
    int x_84 = x_6.x_GLF_uniform_int_values[0].el;
    int x_87 = x_6.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_78), float(x_81), float(x_84), float(x_87));
  } else {
    int x_91 = x_6.x_GLF_uniform_int_values[0].el;
    float x_92 = float(x_91);
    x_GLF_color = vec4(x_92, x_92, x_92, x_92);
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


