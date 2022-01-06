#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct buf2 {
  float one;
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_6;
layout (binding = 2) uniform buf2_1 {
  float one;
} x_11;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_13;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f0 = 0.0f;
  float f1 = 0.0f;
  float f2 = 0.0f;
  float f3 = 0.0f;
  float x_36 = x_6.x_GLF_uniform_float_values[0].el;
  f0 = x_36;
  float x_38 = x_6.x_GLF_uniform_float_values[1].el;
  f1 = (x_38 * pow(f0, 4.0f));
  float x_43 = x_6.x_GLF_uniform_float_values[1].el;
  f2 = (x_43 * pow(f0, 4.0f));
  float x_47 = f1;
  float x_48 = f2;
  float x_51 = x_11.one;
  f3 = sqrt((((x_47 - x_48) - x_51) + f0));
  float x_56 = f3;
  int x_59 = x_13.x_GLF_uniform_int_values[0].el;
  if ((int(x_56) == x_59)) {
    int x_65 = x_13.x_GLF_uniform_int_values[0].el;
    int x_68 = x_13.x_GLF_uniform_int_values[1].el;
    int x_71 = x_13.x_GLF_uniform_int_values[1].el;
    int x_74 = x_13.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_65), float(x_68), float(x_71), float(x_74));
  } else {
    int x_78 = x_13.x_GLF_uniform_int_values[1].el;
    float x_79 = float(x_78);
    x_GLF_color = vec4(x_79, x_79, x_79, x_79);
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


