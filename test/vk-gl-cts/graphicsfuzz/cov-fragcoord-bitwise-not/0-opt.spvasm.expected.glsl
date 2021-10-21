SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  float x_28 = tint_symbol.x;
  a = int(x_28);
  if ((~(a) < 0)) {
    int x_36 = x_7.x_GLF_uniform_int_values[1].el;
    a = x_36;
  }
  int x_37 = a;
  int x_39 = x_7.x_GLF_uniform_int_values[1].el;
  if ((x_37 == x_39)) {
    int x_45 = x_7.x_GLF_uniform_int_values[1].el;
    int x_48 = x_7.x_GLF_uniform_int_values[0].el;
    int x_51 = x_7.x_GLF_uniform_int_values[0].el;
    int x_54 = x_7.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_45), float(x_48), float(x_51), float(x_54));
  } else {
    int x_58 = x_7.x_GLF_uniform_int_values[0].el;
    float x_59 = float(x_58);
    x_GLF_color = vec4(x_59, x_59, x_59, x_59);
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
ERROR: 0:49: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:49: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



