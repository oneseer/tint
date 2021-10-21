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
  int i = 0;
  float x_32 = tint_symbol.x;
  int x_35 = x_7.x_GLF_uniform_int_values[1].el;
  a = ((int(x_32) < x_35) ? 0 : -1);
  i = 0;
  {
    for(; (i < 5); i = (i + 1)) {
      a = (a / 2);
    }
  }
  if ((a == 0)) {
    int x_55 = x_7.x_GLF_uniform_int_values[0].el;
    int x_58 = x_7.x_GLF_uniform_int_values[1].el;
    int x_61 = x_7.x_GLF_uniform_int_values[1].el;
    int x_64 = x_7.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_55), float(x_58), float(x_61), float(x_64));
  } else {
    int x_68 = x_7.x_GLF_uniform_int_values[1].el;
    float x_69 = float(x_68);
    x_GLF_color = vec4(x_69, x_69, x_69, x_69);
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
ERROR: 0:51: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:51: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



