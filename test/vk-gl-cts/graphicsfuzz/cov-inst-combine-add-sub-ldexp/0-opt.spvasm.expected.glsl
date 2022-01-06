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
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
} x_6;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int i = 0;
  float b = 0.0f;
  int x_34 = x_6.x_GLF_uniform_int_values[1].el;
  a = x_34;
  a = (a + 1);
  int x_38 = x_6.x_GLF_uniform_int_values[1].el;
  i = x_38;
  while (true) {
    int x_43 = i;
    int x_45 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_43 < x_45)) {
    } else {
      break;
    }
    b = ldexp(float(i), -(a));
    {
      i = (i + 1);
    }
  }
  float x_55 = b;
  float x_57 = x_10.x_GLF_uniform_float_values[0].el;
  if ((x_55 == x_57)) {
    int x_63 = x_6.x_GLF_uniform_int_values[2].el;
    int x_66 = x_6.x_GLF_uniform_int_values[1].el;
    int x_69 = x_6.x_GLF_uniform_int_values[1].el;
    int x_72 = x_6.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_63), float(x_66), float(x_69), float(x_72));
  } else {
    float x_75 = b;
    x_GLF_color = vec4(x_75, x_75, x_75, x_75);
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


