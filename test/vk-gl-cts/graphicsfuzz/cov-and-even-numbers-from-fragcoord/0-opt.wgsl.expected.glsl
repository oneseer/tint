SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_8;

void main_1() {
  ivec2 v = ivec2(0, 0);
  float x_39 = tint_symbol.y;
  float x_41 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_39 < x_41)) {
    int x_47 = x_8.x_GLF_uniform_int_values[0].el;
    float x_48 = float(x_47);
    x_GLF_color = vec4(x_48, x_48, x_48, x_48);
  } else {
    vec4 x_50 = tint_symbol;
    float x_53 = x_6.x_GLF_uniform_float_values[1].el;
    float x_55 = x_6.x_GLF_uniform_float_values[0].el;
    float x_59 = x_6.x_GLF_uniform_float_values[2].el;
    v = ivec2(((vec2(x_50.x, x_50.y) - vec2(x_53, x_55)) * x_59));
    float x_63 = x_6.x_GLF_uniform_float_values[1].el;
    int x_65 = v.y;
    int x_67 = x_8.x_GLF_uniform_int_values[1].el;
    int x_70 = x_8.x_GLF_uniform_int_values[1].el;
    int x_74 = v.x;
    int x_76 = x_8.x_GLF_uniform_int_values[1].el;
    float x_80 = x_6.x_GLF_uniform_float_values[1].el;
    x_GLF_color = vec4(x_63, float(((x_65 - x_67) & x_70)), float((x_74 & x_76)), x_80);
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



