#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[5];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[5];
} x_6;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  mat2 M1 = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  float a = 0.0f;
  int c = 0;
  float x_41 = x_6.x_GLF_uniform_float_values[1].el;
  float x_43 = x_6.x_GLF_uniform_float_values[2].el;
  float x_45 = x_6.x_GLF_uniform_float_values[3].el;
  float x_47 = x_6.x_GLF_uniform_float_values[4].el;
  M1 = mat2(vec2(x_41, x_43), vec2(x_45, x_47));
  float x_52 = x_6.x_GLF_uniform_float_values[1].el;
  a = x_52;
  int x_54 = x_10.x_GLF_uniform_int_values[1].el;
  c = x_54;
  while (true) {
    int x_59 = c;
    int x_61 = x_10.x_GLF_uniform_int_values[0].el;
    if ((x_59 < x_61)) {
    } else {
      break;
    }
    int x_65 = x_10.x_GLF_uniform_int_values[2].el;
    float x_70 = M1[x_65][clamp(~(c), 0, 1)];
    a = (a + x_70);
    {
      c = (c + 1);
    }
  }
  float x_75 = a;
  float x_77 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_75 == x_77)) {
    int x_83 = x_10.x_GLF_uniform_int_values[2].el;
    int x_86 = x_10.x_GLF_uniform_int_values[1].el;
    int x_89 = x_10.x_GLF_uniform_int_values[1].el;
    int x_92 = x_10.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_83), float(x_86), float(x_89), float(x_92));
  } else {
    int x_96 = x_10.x_GLF_uniform_int_values[2].el;
    float x_97 = float(x_96);
    x_GLF_color = vec4(x_97, x_97, x_97, x_97);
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


