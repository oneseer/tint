SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_11;

float func_f1_(inout float x) {
  while (true) {
    if (true) {
    } else {
      break;
    }
    while (true) {
      float x_77 = tint_symbol.y;
      float x_79 = x_8.x_GLF_uniform_float_values[2].el;
      if ((x_77 < x_79)) {
        while (true) {
          {
            float x_88 = tint_symbol.x;
            float x_90 = x_8.x_GLF_uniform_float_values[2].el;
            if ((x_88 < x_90)) {
            } else {
              break;
            }
          }
        }
      }
      float x_92 = x;
      float x_94 = x_8.x_GLF_uniform_float_values[3].el;
      if ((x_92 < x_94)) {
        float x_99 = x_8.x_GLF_uniform_float_values[1].el;
        return x_99;
      }
      {
        float x_101 = tint_symbol.y;
        float x_103 = x_8.x_GLF_uniform_float_values[2].el;
        if ((x_101 < x_103)) {
        } else {
          break;
        }
      }
    }
  }
  float x_106 = x_8.x_GLF_uniform_float_values[0].el;
  return x_106;
}

void main_1() {
  float param = 0.0f;
  float x_41 = tint_symbol.x;
  param = x_41;
  float x_42 = func_f1_(param);
  float x_44 = x_8.x_GLF_uniform_float_values[1].el;
  if ((x_42 == x_44)) {
    int x_50 = x_11.x_GLF_uniform_int_values[0].el;
    int x_53 = x_11.x_GLF_uniform_int_values[1].el;
    int x_56 = x_11.x_GLF_uniform_int_values[1].el;
    int x_59 = x_11.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_50), float(x_53), float(x_56), float(x_59));
  } else {
    int x_63 = x_11.x_GLF_uniform_int_values[1].el;
    float x_64 = float(x_63);
    x_GLF_color = vec4(x_64, x_64, x_64, x_64);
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
ERROR: 0:93: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:93: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



