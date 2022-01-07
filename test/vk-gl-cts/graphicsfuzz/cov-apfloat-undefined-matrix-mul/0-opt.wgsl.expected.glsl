#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[12];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_int_values[12];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
} x_15;

void main_1() {
  mat3x4 m0 = mat3x4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  mat3x4 m1 = mat3x4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  vec3 undefined = vec3(0.0f, 0.0f, 0.0f);
  vec3 defined = vec3(0.0f, 0.0f, 0.0f);
  vec4 v0 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 v1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 v2 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 v3 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int x_17 = x_6.x_GLF_uniform_int_values[4].el;
  int x_18 = x_6.x_GLF_uniform_int_values[5].el;
  int x_19 = x_6.x_GLF_uniform_int_values[6].el;
  int x_20 = x_6.x_GLF_uniform_int_values[10].el;
  int x_21 = x_6.x_GLF_uniform_int_values[7].el;
  int x_22 = x_6.x_GLF_uniform_int_values[8].el;
  int x_23 = x_6.x_GLF_uniform_int_values[11].el;
  int x_24 = x_6.x_GLF_uniform_int_values[1].el;
  int x_25 = x_6.x_GLF_uniform_int_values[2].el;
  int x_26 = x_6.x_GLF_uniform_int_values[3].el;
  m0 = mat3x4(vec4(float(x_17), float(x_18), float(x_19), 4.0f), vec4(float(x_20), float(x_21), float(x_22), 8.0f), vec4(float(x_23), float(x_24), float(x_25), float(x_26)));
  int x_27 = x_6.x_GLF_uniform_int_values[4].el;
  float x_104 = float(x_27);
  m1 = mat3x4(vec4(x_104, 0.0f, 0.0f, 0.0f), vec4(0.0f, x_104, 0.0f, 0.0f), vec4(0.0f, 0.0f, x_104, 0.0f));
  undefined = ldexp(vec3(1.0f, 1.0f, 1.0f), ivec3(500, 500, 500));
  int x_28 = x_6.x_GLF_uniform_int_values[4].el;
  float x_111 = float(x_28);
  int x_29 = x_6.x_GLF_uniform_int_values[0].el;
  defined = ldexp(vec3(x_111, x_111, x_111), ivec3(x_29, x_29, x_29));
  v0 = (m0 * undefined);
  v1 = (m1 * undefined);
  v2 = (m0 * defined);
  v3 = (m1 * defined);
  float x_129 = v2.x;
  float x_131 = v3.x;
  if ((x_129 > x_131)) {
    int x_30 = x_6.x_GLF_uniform_int_values[4].el;
    int x_31 = x_6.x_GLF_uniform_int_values[9].el;
    int x_32 = x_6.x_GLF_uniform_int_values[9].el;
    int x_33 = x_6.x_GLF_uniform_int_values[4].el;
    x_GLF_color = vec4(float(x_30), float(x_31), float(x_32), float(x_33));
  } else {
    int x_34 = x_6.x_GLF_uniform_int_values[9].el;
    float x_146 = float(x_34);
    x_GLF_color = vec4(x_146, x_146, x_146, x_146);
  }
  float x_149 = v0.x;
  float x_151 = v1.x;
  if ((x_149 < x_151)) {
    float x_156 = x_15.x_GLF_uniform_float_values[0].el;
    x_GLF_color.y = x_156;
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


