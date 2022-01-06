#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
} x_6;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float A1[3] = float[3](0.0f, 0.0f, 0.0f);
  int a = 0;
  float b = 0.0f;
  bool c = false;
  bool x_36 = false;
  float x_38 = x_6.x_GLF_uniform_float_values[2].el;
  float x_40 = x_6.x_GLF_uniform_float_values[0].el;
  float x_42 = x_6.x_GLF_uniform_float_values[1].el;
  float tint_symbol_2[3] = float[3](x_38, x_40, x_42);
  A1 = tint_symbol_2;
  int x_45 = x_9.x_GLF_uniform_int_values[0].el;
  int x_47 = x_9.x_GLF_uniform_int_values[0].el;
  int x_49 = x_9.x_GLF_uniform_int_values[1].el;
  a = clamp(x_45, x_47, x_49);
  int x_51 = a;
  int x_53 = x_9.x_GLF_uniform_int_values[1].el;
  int x_55 = x_9.x_GLF_uniform_int_values[0].el;
  float x_58 = A1[clamp(x_51, x_53, x_55)];
  b = x_58;
  float x_59 = b;
  int x_61 = x_9.x_GLF_uniform_int_values[1].el;
  float x_63 = A1[x_61];
  if ((x_59 < x_63)) {
    float x_69 = x_6.x_GLF_uniform_float_values[0].el;
    float x_71 = x_6.x_GLF_uniform_float_values[2].el;
    x_36 = (x_69 > x_71);
  } else {
    float x_74 = x_6.x_GLF_uniform_float_values[0].el;
    int x_76 = x_9.x_GLF_uniform_int_values[2].el;
    float x_78 = A1[x_76];
    x_36 = (x_74 < x_78);
  }
  c = x_36;
  if (c) {
    int x_86 = x_9.x_GLF_uniform_int_values[0].el;
    int x_89 = x_9.x_GLF_uniform_int_values[1].el;
    int x_92 = x_9.x_GLF_uniform_int_values[1].el;
    int x_95 = x_9.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_86), float(x_89), float(x_92), float(x_95));
  } else {
    float x_99 = x_6.x_GLF_uniform_float_values[0].el;
    x_GLF_color = vec4(x_99, x_99, x_99, x_99);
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


