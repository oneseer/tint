SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[10];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

uniform buf1 x_7;
uniform buf0 x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float nan = 0.0f;
  vec4 undefined = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  bool x_83 = false;
  bool x_84_phi = false;
  nan = asfloat(-1);
  int x_43 = x_7.x_GLF_uniform_int_values[0].el;
  int x_46 = x_7.x_GLF_uniform_int_values[1].el;
  int x_49 = x_7.x_GLF_uniform_int_values[2].el;
  int x_52 = x_7.x_GLF_uniform_int_values[3].el;
  int x_56 = x_7.x_GLF_uniform_int_values[4].el;
  int x_59 = x_7.x_GLF_uniform_int_values[5].el;
  int x_62 = x_7.x_GLF_uniform_int_values[6].el;
  int x_65 = x_7.x_GLF_uniform_int_values[7].el;
  float x_68 = nan;
  undefined = lerp(vec4(float(x_43), float(x_46), float(x_49), float(x_52)), vec4(float(x_56), float(x_59), float(x_62), float(x_65)), vec4(x_68, x_68, x_68, x_68));
  int x_72 = x_7.x_GLF_uniform_int_values[0].el;
  int x_74 = x_7.x_GLF_uniform_int_values[9].el;
  bool x_75 = (x_72 == x_74);
  x_84_phi = x_75;
  if (!(x_75)) {
    float x_80 = undefined.x;
    float x_82 = x_9.x_GLF_uniform_float_values[0].el;
    x_83 = (x_80 > x_82);
    x_84_phi = x_83;
  }
  if (x_84_phi) {
    int x_89 = x_7.x_GLF_uniform_int_values[0].el;
    int x_92 = x_7.x_GLF_uniform_int_values[8].el;
    int x_95 = x_7.x_GLF_uniform_int_values[8].el;
    int x_98 = x_7.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_89), float(x_92), float(x_95), float(x_98));
  } else {
    int x_102 = x_7.x_GLF_uniform_int_values[8].el;
    float x_103 = float(x_102);
    x_GLF_color = vec4(x_103, x_103, x_103, x_103);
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



