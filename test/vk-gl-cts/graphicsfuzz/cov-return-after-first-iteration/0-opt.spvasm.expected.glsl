SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};
struct buf2 {
  vec2 injectionSwitch;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_7;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_9;
uniform buf2 x_11;

void main_1() {
  int i = 0;
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  int x_42 = x_7.x_GLF_uniform_int_values[1].el;
  i = x_42;
  while (true) {
    int x_47 = i;
    int x_49 = x_7.x_GLF_uniform_int_values[0].el;
    if ((x_47 < x_49)) {
    } else {
      break;
    }
    int x_52 = i;
    int x_54 = x_7.x_GLF_uniform_int_values[1].el;
    if ((x_52 != x_54)) {
      return;
    }
    {
      i = (i + 1);
    }
  }
  float x_61 = tint_symbol.y;
  float x_63 = x_9.x_GLF_uniform_float_values[0].el;
  if ((x_61 < x_63)) {
    return;
  }
  float x_68 = x_11.injectionSwitch.y;
  x_GLF_color = vec4(vec3(1.0f, 1.0f, 1.0f).x, vec3(1.0f, 1.0f, 1.0f).y, vec3(1.0f, 1.0f, 1.0f).z, x_68);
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
ERROR: 0:67: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:67: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



