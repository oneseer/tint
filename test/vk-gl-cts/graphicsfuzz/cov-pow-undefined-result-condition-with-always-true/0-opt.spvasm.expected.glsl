#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct buf2 {
  int zero;
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_6;
layout (binding = 2) uniform buf2_1 {
  int zero;
} x_8;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f = 0.0f;
  bool x_48 = false;
  bool x_49_phi = false;
  float x_33 = x_6.x_GLF_uniform_float_values[1].el;
  f = pow(-(x_33), sinh(1.0f));
  float x_37 = f;
  float x_39 = x_6.x_GLF_uniform_float_values[0].el;
  bool x_40 = (x_37 == x_39);
  x_49_phi = x_40;
  if (!(x_40)) {
    int x_45 = x_8.zero;
    int x_47 = x_10.x_GLF_uniform_int_values[0].el;
    x_48 = (x_45 == x_47);
    x_49_phi = x_48;
  }
  if (x_49_phi) {
    int x_54 = x_10.x_GLF_uniform_int_values[1].el;
    int x_57 = x_10.x_GLF_uniform_int_values[0].el;
    int x_60 = x_10.x_GLF_uniform_int_values[0].el;
    int x_63 = x_10.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_54), float(x_57), float(x_60), float(x_63));
  } else {
    int x_67 = x_10.x_GLF_uniform_int_values[0].el;
    float x_68 = float(x_67);
    x_GLF_color = vec4(x_68, x_68, x_68, x_68);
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


