SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  float zero;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_11;

float func_i1_(inout int b) {
  int ndx = 0;
  int i = 0;
  ndx = 0;
  {
    for(; (ndx < 2); ndx = (ndx + 1)) {
      float x_104 = tint_symbol.x;
      if ((x_104 < 0.0f)) {
        i = 0;
        {
          for(; (i < 2); i = (i + 1)) {
            if ((int(cosh(vec2(1.0f, 800.0f)).x) <= 1)) {
              discard;
            }
          }
        }
      }
    }
  }
  int x_125 = b;
  if ((x_125 > 1)) {
    return 3.0f;
  }
  float x_130 = tint_symbol.x;
  if ((x_130 < 0.0f)) {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  }
  return 5.0f;
}

void main_1() {
  float f = 0.0f;
  int param = 0;
  int x_1 = 0;
  int param_1 = 0;
  x_GLF_color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
  f = 0.0f;
  while (true) {
    float x_54 = x_GLF_color.y;
    if ((int(x_54) < 0)) {
      discard;
    } else {
      float x_61 = x_11.zero;
      param = int(x_61);
      float x_63 = func_i1_(param);
      f = x_63;
    }
    float x_65 = x_GLF_color.y;
    if ((int(x_65) > 65)) {
      discard;
    }
    x_1 = 0;
    while (true) {
      int x_74 = x_1;
      float x_76 = x_11.zero;
      if ((x_74 < (int(x_76) + 1))) {
      } else {
        break;
      }
      param_1 = (x_1 + 10);
      float x_83 = func_i1_(param_1);
      f = x_83;
      {
        x_1 = (x_1 + 1);
      }
    }
    {
      float x_87 = x_11.zero;
      if ((int(x_87) > 1)) {
      } else {
        break;
      }
    }
  }
  if ((f == 3.0f)) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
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
ERROR: 0:104: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:104: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



