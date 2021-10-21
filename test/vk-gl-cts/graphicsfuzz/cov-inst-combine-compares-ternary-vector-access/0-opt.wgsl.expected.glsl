SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_10;

void main_1() {
  int a = 0;
  float b = 0.0f;
  float x_39 = tint_symbol.y;
  float x_41 = x_7.x_GLF_uniform_float_values[0].el;
  a = ((x_39 >= x_41) ? 0 : 2);
  float x_45 = x_7.x_GLF_uniform_float_values[1].el;
  float x_47 = x_7.x_GLF_uniform_float_values[2].el;
  float x_49 = x_7.x_GLF_uniform_float_values[3].el;
  b = vec3(x_45, x_47, x_49)[a];
  float x_53 = b;
  float x_55 = x_7.x_GLF_uniform_float_values[1].el;
  if ((x_53 == x_55)) {
    int x_61 = x_10.x_GLF_uniform_int_values[0].el;
    int x_64 = x_10.x_GLF_uniform_int_values[1].el;
    int x_67 = x_10.x_GLF_uniform_int_values[1].el;
    int x_70 = x_10.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_61), float(x_64), float(x_67), float(x_70));
  } else {
    int x_74 = x_10.x_GLF_uniform_int_values[0].el;
    float x_75 = float(x_74);
    x_GLF_color = vec4(x_75, x_75, x_75, x_75);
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
ERROR: 0:58: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:58: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



