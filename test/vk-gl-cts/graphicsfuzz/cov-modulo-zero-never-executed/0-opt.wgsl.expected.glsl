SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf2 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};
struct tint_padded_array_element_2 {
  uint el;
};
struct buf1 {
  tint_padded_array_element_2 x_GLF_uniform_uint_values[1];
};

uniform buf2 x_8;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_10;
uniform buf1 x_12;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  uint a = 0u;
  int b = 0;
  a = 0u;
  int x_41 = x_8.x_GLF_uniform_int_values[1].el;
  b = x_41;
  float x_43 = tint_symbol.x;
  float x_45 = x_10.x_GLF_uniform_float_values[0].el;
  if ((x_43 < x_45)) {
    uint x_50 = x_12.x_GLF_uniform_uint_values[0].el;
    b = asint((x_50 % a));
  }
  int x_54 = b;
  int x_56 = x_8.x_GLF_uniform_int_values[1].el;
  if ((x_54 == x_56)) {
    int x_62 = x_8.x_GLF_uniform_int_values[1].el;
    int x_65 = x_8.x_GLF_uniform_int_values[0].el;
    int x_68 = x_8.x_GLF_uniform_int_values[0].el;
    int x_71 = x_8.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_62), float(x_65), float(x_68), float(x_71));
  } else {
    int x_75 = x_8.x_GLF_uniform_int_values[0].el;
    float x_76 = float(x_75);
    x_GLF_color = vec4(x_76, x_76, x_76, x_76);
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_3 {
  vec4 gl_FragCoord_param;
};
struct tint_symbol_4 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_1_inner(vec4 gl_FragCoord_param) {
  tint_symbol = gl_FragCoord_param;
  main_1();
  main_out tint_symbol_5 = main_out(x_GLF_color);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.gl_FragCoord_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_3 inputs;
  inputs.gl_FragCoord_param = gl_Position;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


Error parsing GLSL shader:
ERROR: 0:39: 'asint' : no matching overloaded function found 
ERROR: 0:39: 'assign' :  cannot convert from ' const float' to ' temp mediump int'
ERROR: 0:39: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



