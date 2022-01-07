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
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int f1_vf2_(inout vec2 v1) {
  bool x_99 = false;
  bool x_100_phi = false;
  float x_89 = v1.x;
  float x_91 = x_7.x_GLF_uniform_float_values[0].el;
  bool x_92 = (x_89 == x_91);
  x_100_phi = x_92;
  if (x_92) {
    float x_96 = v1.y;
    float x_98 = x_7.x_GLF_uniform_float_values[1].el;
    x_99 = (x_96 == x_98);
    x_100_phi = x_99;
  }
  if (x_100_phi) {
    int x_104 = x_9.x_GLF_uniform_int_values[1].el;
    return x_104;
  }
  int x_106 = x_9.x_GLF_uniform_int_values[0].el;
  return x_106;
}

void main_1() {
  mat2 m1 = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  mat2 m2 = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  vec2 v1_1 = vec2(0.0f, 0.0f);
  int a = 0;
  vec2 param = vec2(0.0f, 0.0f);
  float x_45 = x_7.x_GLF_uniform_float_values[0].el;
  float x_47 = x_7.x_GLF_uniform_float_values[1].el;
  float x_50 = x_7.x_GLF_uniform_float_values[1].el;
  float x_52 = x_7.x_GLF_uniform_float_values[1].el;
  m1 = mat2(vec2(x_45, -(x_47)), vec2(x_50, sin(x_52)));
  m2 = (m1 * m1);
  float x_61 = x_7.x_GLF_uniform_float_values[0].el;
  v1_1 = (vec2(x_61, x_61) * m2);
  param = v1_1;
  int x_66 = f1_vf2_(param);
  a = x_66;
  int x_67 = a;
  int x_69 = x_9.x_GLF_uniform_int_values[1].el;
  if ((x_67 == x_69)) {
    float x_75 = x_7.x_GLF_uniform_float_values[0].el;
    float x_77 = x_7.x_GLF_uniform_float_values[1].el;
    float x_79 = x_7.x_GLF_uniform_float_values[1].el;
    float x_81 = x_7.x_GLF_uniform_float_values[0].el;
    x_GLF_color = vec4(x_75, x_77, x_79, x_81);
  } else {
    int x_84 = x_9.x_GLF_uniform_int_values[1].el;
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


