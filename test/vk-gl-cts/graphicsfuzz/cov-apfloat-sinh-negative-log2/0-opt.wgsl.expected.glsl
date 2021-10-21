SKIP: FAILED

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

uniform buf0 x_6;
uniform buf1 x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float undefined = 0.0f;
  bool x_45 = false;
  bool x_46_phi = false;
  undefined = sinh(asfloat(0x7f800000u));
  int x_10 = x_6.x_GLF_uniform_int_values[0].el;
  bool x_38 = (1 == x_10);
  x_46_phi = x_38;
  if (!(x_38)) {
    float x_42 = undefined;
    float x_44 = x_8.x_GLF_uniform_float_values[0].el;
    x_45 = (x_42 > x_44);
    x_46_phi = x_45;
  }
  if (x_46_phi) {
    int x_12 = x_6.x_GLF_uniform_int_values[0].el;
    int x_13 = x_6.x_GLF_uniform_int_values[1].el;
    int x_14 = x_6.x_GLF_uniform_int_values[1].el;
    int x_15 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_12), float(x_13), float(x_14), float(x_15));
  } else {
    int x_16 = x_6.x_GLF_uniform_int_values[1].el;
    float x_60 = float(x_16);
    x_GLF_color = vec4(x_60, x_60, x_60, x_60);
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


Error parsing GLSL shader:
ERROR: 0:25: 'asfloat' : no matching overloaded function found 
ERROR: 0:25: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



