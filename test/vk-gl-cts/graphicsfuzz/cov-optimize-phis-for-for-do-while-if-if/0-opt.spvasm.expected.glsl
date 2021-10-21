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
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

uniform buf1 x_7;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_11;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int i = 0;
  int j = 0;
  int x_36 = x_7.x_GLF_uniform_int_values[2].el;
  a = x_36;
  int x_38 = x_7.x_GLF_uniform_int_values[2].el;
  i = x_38;
  while (true) {
    int x_43 = i;
    int x_45 = x_7.x_GLF_uniform_int_values[0].el;
    if ((x_43 < x_45)) {
    } else {
      break;
    }
    int x_49 = x_7.x_GLF_uniform_int_values[2].el;
    j = x_49;
    while (true) {
      int x_54 = j;
      int x_56 = x_7.x_GLF_uniform_int_values[0].el;
      if ((x_54 < x_56)) {
      } else {
        break;
      }
      while (true) {
        int x_64 = x_7.x_GLF_uniform_int_values[1].el;
        a = x_64;
        float x_66 = tint_symbol.y;
        float x_68 = x_11.x_GLF_uniform_float_values[0].el;
        if ((x_66 < x_68)) {
          discard;
        }
        {
          int x_72 = a;
          int x_74 = x_7.x_GLF_uniform_int_values[1].el;
          if ((x_72 < x_74)) {
          } else {
            break;
          }
        }
      }
      float x_77 = tint_symbol.y;
      float x_79 = x_11.x_GLF_uniform_float_values[0].el;
      if ((x_77 < x_79)) {
        break;
      }
      {
        j = (j + 1);
      }
    }
    {
      i = (i + 1);
    }
  }
  int x_87 = a;
  int x_89 = x_7.x_GLF_uniform_int_values[1].el;
  if ((x_87 == x_89)) {
    int x_94 = a;
    int x_97 = x_7.x_GLF_uniform_int_values[2].el;
    int x_100 = x_7.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_94), float(x_97), float(x_100), float(a));
  } else {
    int x_106 = x_7.x_GLF_uniform_int_values[2].el;
    float x_107 = float(x_106);
    x_GLF_color = vec4(x_107, x_107, x_107, x_107);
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
ERROR: 0:101: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:101: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



