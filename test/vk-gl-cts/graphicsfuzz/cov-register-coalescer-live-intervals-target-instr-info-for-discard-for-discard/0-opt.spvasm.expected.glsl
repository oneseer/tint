SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[2];
};

uniform buf1 x_7;
uniform buf0 x_9;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_v1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int i = 0;
  int j = 0;
  int x_36 = x_7.x_GLF_uniform_int_values[1].el;
  i = x_36;
  while (true) {
    int x_41 = i;
    int x_43 = x_7.x_GLF_uniform_int_values[0].el;
    if ((x_41 < x_43)) {
    } else {
      break;
    }
    float x_47 = x_9.x_GLF_uniform_float_values[0].el;
    float x_49 = x_9.x_GLF_uniform_float_values[1].el;
    if ((x_47 > x_49)) {
      discard;
    }
    int x_54 = x_7.x_GLF_uniform_int_values[1].el;
    j = x_54;
    while (true) {
      int x_59 = j;
      int x_61 = x_7.x_GLF_uniform_int_values[0].el;
      if ((x_59 < x_61)) {
      } else {
        break;
      }
      float x_65 = tint_symbol.x;
      float x_67 = x_9.x_GLF_uniform_float_values[0].el;
      if ((x_65 < x_67)) {
        discard;
      }
      int x_72 = x_7.x_GLF_uniform_int_values[2].el;
      int x_75 = x_7.x_GLF_uniform_int_values[1].el;
      int x_78 = x_7.x_GLF_uniform_int_values[1].el;
      int x_81 = x_7.x_GLF_uniform_int_values[2].el;
      x_GLF_v1 = vec4(float(x_72), float(x_75), float(x_78), float(x_81));
      {
        j = (j + 1);
      }
    }
    {
      i = (i + 1);
    }
  }
  return;
}

struct main_out {
  vec4 x_GLF_v1_1;
};
struct tint_symbol_3 {
  vec4 gl_FragCoord_param;
};
struct tint_symbol_4 {
  vec4 x_GLF_v1_1;
};

main_out tint_symbol_1_inner(vec4 gl_FragCoord_param) {
  tint_symbol = gl_FragCoord_param;
  main_1();
  main_out tint_symbol_5 = main_out(x_GLF_v1);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.gl_FragCoord_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_v1_1 = inner_result.x_GLF_v1_1;
  return wrapper_result;
}
out vec4 x_GLF_v1_1;
void main() {
  tint_symbol_3 inputs;
  inputs.gl_FragCoord_param = gl_Position;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_v1_1 = outputs.x_GLF_v1_1;
}


Error parsing GLSL shader:
ERROR: 0:79: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:79: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



