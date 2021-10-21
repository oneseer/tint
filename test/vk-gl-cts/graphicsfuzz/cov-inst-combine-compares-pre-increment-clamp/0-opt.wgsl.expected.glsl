SKIP: FAILED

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
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_14;

float f1_f1_(inout float a) {
  int b = 0;
  float c = 0.0f;
  b = 8;
  float x_71 = tint_symbol.y;
  float x_73 = x_9.x_GLF_uniform_float_values[0].el;
  if ((x_71 >= x_73)) {
    b = (b + 1);
    b = (b + 1);
  }
  float x_81 = a;
  float x_83 = x_9.x_GLF_uniform_float_values[1].el;
  if ((x_81 < x_83)) {
    float x_88 = x_9.x_GLF_uniform_float_values[1].el;
    return x_88;
  }
  c = float(clamp(b, 0, 2));
  return c;
}

void main_1() {
  float a_1 = 0.0f;
  float param = 0.0f;
  float x_43 = x_9.x_GLF_uniform_float_values[1].el;
  param = x_43;
  float x_44 = f1_f1_(param);
  a_1 = x_44;
  float x_45 = a_1;
  float x_47 = x_9.x_GLF_uniform_float_values[2].el;
  if ((x_45 == x_47)) {
    int x_53 = x_14.x_GLF_uniform_int_values[1].el;
    int x_56 = x_14.x_GLF_uniform_int_values[0].el;
    int x_59 = x_14.x_GLF_uniform_int_values[0].el;
    int x_62 = x_14.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_53), float(x_56), float(x_59), float(x_62));
  } else {
    int x_66 = x_14.x_GLF_uniform_int_values[0].el;
    float x_67 = float(x_66);
    x_GLF_color = vec4(x_67, x_67, x_67, x_67);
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
ERROR: 0:75: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:75: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



