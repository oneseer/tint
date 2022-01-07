#version 310 es
precision mediump float;

struct S {
  float numbers[3];
};
struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[5];
};
struct buf2 {
  vec2 zeroVec;
};
struct buf3 {
  vec2 oneVec;
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[5];
} x_7;
layout (binding = 2) uniform buf2_1 {
  vec2 zeroVec;
} x_9;
layout (binding = 3) uniform buf3_1 {
  vec2 oneVec;
} x_12;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_15;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  S obj = S(float[3](0.0f, 0.0f, 0.0f));
  float a = 0.0f;
  vec2 x_49 = vec2(0.0f, 0.0f);
  float b = 0.0f;
  float x_51 = x_7.x_GLF_uniform_float_values[3].el;
  float x_53 = x_7.x_GLF_uniform_float_values[2].el;
  float x_55 = x_7.x_GLF_uniform_float_values[4].el;
  float tint_symbol_2[3] = float[3](x_51, x_53, x_55);
  S tint_symbol_3 = S(tint_symbol_2);
  obj = tint_symbol_3;
  float x_59 = x_9.zeroVec.x;
  float x_62 = x_7.x_GLF_uniform_float_values[0].el;
  obj.numbers[int(x_59)] = x_62;
  float x_65 = x_9.zeroVec.x;
  float x_67 = x_7.x_GLF_uniform_float_values[0].el;
  if ((x_65 > x_67)) {
    vec2 x_73 = x_9.zeroVec;
    x_49 = x_73;
  } else {
    vec2 x_75 = x_12.oneVec;
    x_49 = x_75;
  }
  float x_77 = x_49.y;
  a = x_77;
  float x_79 = x_7.x_GLF_uniform_float_values[0].el;
  float x_80 = a;
  int x_82 = x_15.x_GLF_uniform_int_values[0].el;
  float x_84 = obj.numbers[x_82];
  b = mix(x_79, x_80, x_84);
  float x_86 = b;
  float x_88 = x_7.x_GLF_uniform_float_values[2].el;
  float x_91 = x_7.x_GLF_uniform_float_values[1].el;
  if ((distance(x_86, x_88) < x_91)) {
    int x_97 = x_15.x_GLF_uniform_int_values[0].el;
    int x_100 = x_15.x_GLF_uniform_int_values[1].el;
    int x_103 = x_15.x_GLF_uniform_int_values[1].el;
    int x_106 = x_15.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_97), float(x_100), float(x_103), float(x_106));
  } else {
    int x_110 = x_15.x_GLF_uniform_int_values[1].el;
    float x_111 = float(x_110);
    x_GLF_color = vec4(x_111, x_111, x_111, x_111);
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
  main_out tint_symbol_4 = main_out(x_GLF_color);
  return tint_symbol_4;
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


