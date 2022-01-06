#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
} x_6;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f0 = 0.0f;
  float f1 = 0.0f;
  int i = 0;
  bool x_63 = false;
  bool x_64_phi = false;
  float x_34 = x_6.x_GLF_uniform_float_values[0].el;
  f0 = x_34;
  float x_36 = x_6.x_GLF_uniform_float_values[0].el;
  f1 = x_36;
  int x_38 = x_10.x_GLF_uniform_int_values[1].el;
  i = x_38;
  while (true) {
    int x_43 = i;
    int x_45 = x_10.x_GLF_uniform_int_values[0].el;
    if ((x_43 < x_45)) {
    } else {
      break;
    }
    f0 = abs((1.100000024f * f0));
    f1 = f0;
    {
      i = (i + 1);
    }
  }
  float x_54 = f1;
  float x_56 = x_6.x_GLF_uniform_float_values[1].el;
  bool x_57 = (x_54 > x_56);
  x_64_phi = x_57;
  if (x_57) {
    float x_60 = f1;
    float x_62 = x_6.x_GLF_uniform_float_values[2].el;
    x_63 = (x_60 < x_62);
    x_64_phi = x_63;
  }
  if (x_64_phi) {
    int x_69 = x_10.x_GLF_uniform_int_values[2].el;
    int x_72 = x_10.x_GLF_uniform_int_values[1].el;
    int x_75 = x_10.x_GLF_uniform_int_values[1].el;
    int x_78 = x_10.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_69), float(x_72), float(x_75), float(x_78));
  } else {
    int x_82 = x_10.x_GLF_uniform_int_values[1].el;
    float x_83 = float(x_82);
    x_GLF_color = vec4(x_83, x_83, x_83, x_83);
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


