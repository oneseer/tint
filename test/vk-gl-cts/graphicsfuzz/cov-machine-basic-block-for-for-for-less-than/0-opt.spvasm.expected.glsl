SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[6];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_6;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_12;

void main_1() {
  int data[5] = int[5](0, 0, 0, 0, 0);
  int a = 0;
  int i = 0;
  int j = 0;
  int i_1 = 0;
  int x_45 = x_6.x_GLF_uniform_int_values[0].el;
  int x_48 = x_6.x_GLF_uniform_int_values[5].el;
  int x_51 = x_6.x_GLF_uniform_int_values[5].el;
  int x_54 = x_6.x_GLF_uniform_int_values[0].el;
  x_GLF_color = vec4(float(x_45), float(x_48), float(x_51), float(x_54));
  int x_58 = x_6.x_GLF_uniform_int_values[1].el;
  int x_60 = x_6.x_GLF_uniform_int_values[2].el;
  int x_62 = x_6.x_GLF_uniform_int_values[3].el;
  int x_64 = x_6.x_GLF_uniform_int_values[4].el;
  int x_66 = x_6.x_GLF_uniform_int_values[0].el;
  int tint_symbol_5[5] = int[5](x_58, x_60, x_62, x_64, x_66);
  data = tint_symbol_5;
  int x_69 = x_6.x_GLF_uniform_int_values[5].el;
  a = x_69;
  while (true) {
    int x_74 = a;
    int x_76 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_74 < x_76)) {
    } else {
      break;
    }
    int x_80 = x_6.x_GLF_uniform_int_values[5].el;
    i = x_80;
    while (true) {
      int x_85 = i;
      int x_87 = x_6.x_GLF_uniform_int_values[1].el;
      if ((x_85 < x_87)) {
      } else {
        break;
      }
      j = i;
      while (true) {
        int x_95 = j;
        int x_97 = x_6.x_GLF_uniform_int_values[1].el;
        if ((x_95 < x_97)) {
        } else {
          break;
        }
        int x_102 = data[i];
        int x_105 = data[j];
        if ((x_102 < x_105)) {
          int x_110 = x_6.x_GLF_uniform_int_values[5].el;
          float x_111 = float(x_110);
          x_GLF_color = vec4(x_111, x_111, x_111, x_111);
        }
        {
          j = (j + 1);
        }
      }
      {
        i = (i + 1);
      }
    }
    {
      a = (a + 1);
    }
  }
  while (true) {
    float x_124 = tint_symbol.x;
    float x_126 = x_12.x_GLF_uniform_float_values[0].el;
    if ((x_124 < x_126)) {
    } else {
      break;
    }
    int x_130 = x_6.x_GLF_uniform_int_values[5].el;
    i_1 = x_130;
    while (true) {
      int x_135 = i_1;
      int x_137 = x_6.x_GLF_uniform_int_values[0].el;
      if ((x_135 < x_137)) {
      } else {
        break;
      }
      int x_141 = x_6.x_GLF_uniform_int_values[5].el;
      float x_142 = float(x_141);
      x_GLF_color = vec4(x_142, x_142, x_142, x_142);
      {
        i_1 = (i_1 + 1);
      }
    }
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
  main_out tint_symbol_6 = main_out(x_GLF_color);
  return tint_symbol_6;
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
ERROR: 0:122: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:122: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



