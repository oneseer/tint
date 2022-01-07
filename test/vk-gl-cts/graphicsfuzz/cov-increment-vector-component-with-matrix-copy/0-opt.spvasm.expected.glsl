#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[4];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_6;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[4];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  vec4 v = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  mat3x4 m = mat3x4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  mat4 indexable = mat4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  int x_44 = x_6.x_GLF_uniform_int_values[0].el;
  a = x_44;
  float x_46 = x_9.x_GLF_uniform_float_values[2].el;
  v = vec4(x_46, x_46, x_46, x_46);
  float x_49 = x_9.x_GLF_uniform_float_values[3].el;
  m = mat3x4(vec4(x_49, 0.0f, 0.0f, 0.0f), vec4(0.0f, x_49, 0.0f, 0.0f), vec4(0.0f, 0.0f, x_49, 0.0f));
  int x_54 = a;
  int x_55 = a;
  float x_57 = x_9.x_GLF_uniform_float_values[0].el;
  m[x_54][x_55] = x_57;
  int x_59 = a;
  mat3x4 x_60 = m;
  int x_78 = a;
  int x_79 = a;
  indexable = mat4(vec4(x_60[0u].x, x_60[0u].y, x_60[0u].z, x_60[0u].w), vec4(x_60[1u].x, x_60[1u].y, x_60[1u].z, x_60[1u].w), vec4(x_60[2u].x, x_60[2u].y, x_60[2u].z, x_60[2u].w), vec4(0.0f, 0.0f, 0.0f, 1.0f));
  float x_81 = indexable[x_78][x_79];
  float x_83 = v[x_59];
  v[x_59] = (x_83 + x_81);
  float x_87 = v.y;
  float x_89 = x_9.x_GLF_uniform_float_values[1].el;
  if ((x_87 == x_89)) {
    int x_95 = x_6.x_GLF_uniform_int_values[0].el;
    int x_98 = x_6.x_GLF_uniform_int_values[1].el;
    int x_101 = x_6.x_GLF_uniform_int_values[1].el;
    int x_104 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_95), float(x_98), float(x_101), float(x_104));
  } else {
    int x_108 = x_6.x_GLF_uniform_int_values[1].el;
    float x_109 = float(x_108);
    x_GLF_color = vec4(x_109, x_109, x_109, x_109);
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


