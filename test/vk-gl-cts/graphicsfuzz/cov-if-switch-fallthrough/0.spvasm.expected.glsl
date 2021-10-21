SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_6;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_8;

void main_1() {
  float x_31 = x_6.x_GLF_uniform_float_values[1].el;
  x_GLF_color = vec4(x_31, x_31, x_31, x_31);
  float x_34 = tint_symbol.y;
  float x_36 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_34 >= x_36)) {
    int x_41 = x_8.x_GLF_uniform_int_values[1].el;
    switch(x_41) {
      case 0:
      case 16: {
        int x_45 = x_8.x_GLF_uniform_int_values[0].el;
        float x_46 = float(x_45);
        float x_47 = float(x_41);
        x_GLF_color = vec4(x_46, x_47, x_47, x_46);
        break;
      }
      default: {
        break;
      }
    }
  }
  int x_50 = x_8.x_GLF_uniform_int_values[1].el;
  int x_52 = x_8.x_GLF_uniform_int_values[0].el;
  if ((x_50 == x_52)) {
    x_GLF_color = vec4(x_36, x_36, x_36, x_36);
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
ERROR: 0:61: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:61: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



