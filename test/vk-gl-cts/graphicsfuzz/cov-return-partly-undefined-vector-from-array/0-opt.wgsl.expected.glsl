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
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_11;

vec2 func_() {
  vec2 v = vec2(0.0f, 0.0f);
  int a = 0;
  vec2 indexable[3] = vec2[3](vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f));
  float x_67 = x_7.x_GLF_uniform_float_values[0].el;
  v.y = x_67;
  a = 2;
  float x_70 = x_7.x_GLF_uniform_float_values[1].el;
  float x_73 = x_7.x_GLF_uniform_float_values[1].el;
  int x_77 = a;
  vec2 tint_symbol_2[3] = vec2[3](vec2(x_70, x_70), vec2(x_73, x_73), v);
  indexable = tint_symbol_2;
  vec2 x_79 = indexable[x_77];
  return x_79;
}

void main_1() {
  vec2 x_40 = func_();
  float x_43 = x_7.x_GLF_uniform_float_values[0].el;
  if ((x_40.y == x_43)) {
    int x_49 = x_11.x_GLF_uniform_int_values[0].el;
    int x_52 = x_11.x_GLF_uniform_int_values[1].el;
    int x_55 = x_11.x_GLF_uniform_int_values[1].el;
    int x_58 = x_11.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_49), float(x_52), float(x_55), float(x_58));
  } else {
    int x_62 = x_11.x_GLF_uniform_int_values[1].el;
    float x_63 = float(x_62);
    x_GLF_color = vec4(x_63, x_63, x_63, x_63);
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


