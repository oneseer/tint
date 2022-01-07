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
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_6;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f = 0.0f;
  bool x_48 = false;
  bool x_49_phi = false;
  f = pow(40.330001831f, ldexp(1.0f, 98980));
  int x_35 = x_6.x_GLF_uniform_int_values[0].el;
  int x_37 = x_6.x_GLF_uniform_int_values[0].el;
  int x_39 = x_6.x_GLF_uniform_int_values[1].el;
  bool x_41 = (x_35 == (x_37 + x_39));
  x_49_phi = x_41;
  if (!(x_41)) {
    float x_45 = f;
    float x_47 = x_8.x_GLF_uniform_float_values[0].el;
    x_48 = (x_45 > x_47);
    x_49_phi = x_48;
  }
  if (x_49_phi) {
    int x_54 = x_6.x_GLF_uniform_int_values[0].el;
    int x_57 = x_6.x_GLF_uniform_int_values[1].el;
    int x_60 = x_6.x_GLF_uniform_int_values[1].el;
    int x_63 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_54), float(x_57), float(x_60), float(x_63));
  } else {
    int x_67 = x_6.x_GLF_uniform_int_values[1].el;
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


