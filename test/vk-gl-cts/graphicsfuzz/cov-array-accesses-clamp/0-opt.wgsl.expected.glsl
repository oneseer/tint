#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
} x_7;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
} x_11;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int arr[3] = int[3](0, 0, 0);
  int a = 0;
  int b = 0;
  int c = 0;
  int x_40 = x_7.x_GLF_uniform_int_values[1].el;
  int x_42 = x_7.x_GLF_uniform_int_values[1].el;
  int x_44 = x_7.x_GLF_uniform_int_values[1].el;
  int tint_symbol_6[3] = int[3](x_40, x_42, x_44);
  arr = tint_symbol_6;
  int x_47 = x_7.x_GLF_uniform_int_values[0].el;
  int x_49 = arr[x_47];
  a = x_49;
  b = (a - 1);
  float x_53 = tint_symbol.x;
  float x_55 = x_11.x_GLF_uniform_float_values[0].el;
  if ((x_53 < x_55)) {
    b = (b + 1);
  }
  int x_62 = x_7.x_GLF_uniform_int_values[0].el;
  c = x_62;
  int x_63 = c;
  int x_65 = x_7.x_GLF_uniform_int_values[1].el;
  int x_67 = x_7.x_GLF_uniform_int_values[2].el;
  arr[clamp(x_63, x_65, x_67)] = b;
  int x_72 = x_7.x_GLF_uniform_int_values[0].el;
  int x_74 = arr[x_72];
  int x_77 = x_7.x_GLF_uniform_int_values[1].el;
  int x_79 = arr[x_77];
  int x_82 = x_7.x_GLF_uniform_int_values[1].el;
  int x_84 = arr[x_82];
  int x_87 = x_7.x_GLF_uniform_int_values[2].el;
  int x_89 = arr[x_87];
  x_GLF_color = vec4(float(x_74), float(x_79), float(x_84), float(x_89));
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_4 {
  vec4 tint_symbol_2;
};
struct tint_symbol_5 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_1_inner(vec4 tint_symbol_2) {
  tint_symbol = tint_symbol_2;
  main_1();
  main_out tint_symbol_7 = main_out(x_GLF_color);
  return tint_symbol_7;
}

tint_symbol_5 tint_symbol_1(tint_symbol_4 tint_symbol_3) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_3.tint_symbol_2);
  tint_symbol_5 wrapper_result = tint_symbol_5(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_4 inputs;
  inputs.tint_symbol_2 = gl_FragCoord;
  tint_symbol_5 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


