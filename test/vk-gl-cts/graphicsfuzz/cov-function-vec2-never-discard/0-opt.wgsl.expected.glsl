SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct buf2 {
  float zero;
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

uniform buf1 x_8;
uniform buf2 x_10;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_13;

bool func_vf2_(inout vec2 pos) {
  float x_62 = pos.x;
  float x_64 = x_8.x_GLF_uniform_float_values[0].el;
  if ((x_62 < x_64)) {
    return true;
  }
  float x_69 = pos.y;
  float x_71 = x_8.x_GLF_uniform_float_values[0].el;
  if ((x_69 > x_71)) {
    return false;
  }
  float x_76 = x_10.zero;
  float x_78 = x_8.x_GLF_uniform_float_values[1].el;
  if ((x_76 > x_78)) {
    return true;
  }
  return true;
}

void main_1() {
  vec2 param = vec2(0.0f, 0.0f);
  vec4 x_42 = tint_symbol;
  param = vec2(x_42.x, x_42.y);
  bool x_44 = func_vf2_(param);
  if (x_44) {
    discard;
  }
  int x_48 = x_13.x_GLF_uniform_int_values[0].el;
  int x_51 = x_13.x_GLF_uniform_int_values[1].el;
  int x_54 = x_13.x_GLF_uniform_int_values[1].el;
  int x_57 = x_13.x_GLF_uniform_int_values[0].el;
  x_GLF_color = vec4(float(x_48), float(x_51), float(x_54), float(x_57));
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
ERROR: 0:71: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:71: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



