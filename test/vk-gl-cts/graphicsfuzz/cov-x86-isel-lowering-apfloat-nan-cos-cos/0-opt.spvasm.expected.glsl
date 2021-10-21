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
  tint_padded_array_element_1 x_GLF_uniform_float_values[2];
};

uniform buf0 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_8;

void main_1() {
  vec2 v1 = vec2(0.0f, 0.0f);
  bool x_54 = false;
  bool x_55_phi = false;
  int x_35 = x_6.x_GLF_uniform_int_values[0].el;
  v1 = cos(cos(asfloat(ivec2(-1, x_35))));
  float x_41 = v1.x;
  x_GLF_color = vec4(x_41, x_41, x_41, x_41);
  float x_44 = v1.y;
  float x_46 = x_8.x_GLF_uniform_float_values[0].el;
  bool x_47 = (x_44 > x_46);
  x_55_phi = x_47;
  if (x_47) {
    float x_51 = v1.y;
    float x_53 = x_8.x_GLF_uniform_float_values[1].el;
    x_54 = (x_51 < x_53);
    x_55_phi = x_54;
  }
  if (x_55_phi) {
    int x_60 = x_6.x_GLF_uniform_int_values[0].el;
    int x_63 = x_6.x_GLF_uniform_int_values[1].el;
    int x_66 = x_6.x_GLF_uniform_int_values[1].el;
    int x_69 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_60), float(x_63), float(x_66), float(x_69));
  } else {
    int x_73 = x_6.x_GLF_uniform_int_values[1].el;
    float x_74 = float(x_73);
    x_GLF_color = vec4(x_74, x_74, x_74, x_74);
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
ERROR: 0:26: 'asfloat' : no matching overloaded function found 
ERROR: 0:26: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



