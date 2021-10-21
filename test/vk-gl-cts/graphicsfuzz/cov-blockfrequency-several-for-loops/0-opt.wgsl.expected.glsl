SKIP: FAILED

#version 310 es
precision mediump float;

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 c = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int a = 0;
  int i1 = 0;
  int i2 = 0;
  int i3 = 0;
  int i4 = 0;
  int i5 = 0;
  int i6 = 0;
  int i7 = 0;
  int i8_1 = 0;
  c = vec4(0.0f, 0.0f, 0.0f, 1.0f);
  a = 0;
  while (true) {
    while (true) {
      c[a] = 1.0f;
      i1 = 0;
      {
        for(; (i1 < 1); i1 = (i1 + 1)) {
          i2 = 0;
          {
            for(; (i2 < 1); i2 = (i2 + 1)) {
              i3 = 0;
              {
                for(; (i3 < 1); i3 = (i3 + 1)) {
                  i4 = 0;
                  {
                    for(; (i4 < 1); i4 = (i4 + 1)) {
                      i5 = 0;
                      {
                        for(; (i5 < 1); i5 = (i5 + 1)) {
                          i6 = 0;
                          {
                            for(; (i6 < 1); i6 = (i6 + 1)) {
                              i7 = 0;
                              {
                                for(; (i7 < 1); i7 = (i7 + 1)) {
                                  i8_1 = 0;
                                  {
                                    for(; (i8_1 < 17); i8_1 = (i8_1 + 1)) {
                                      a = (a + 1);
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
      {
        float x_123 = tint_symbol.x;
        if ((x_123 < -1.0f)) {
        } else {
          break;
        }
      }
    }
    {
      float x_126 = tint_symbol.y;
      if ((x_126 < -1.0f)) {
      } else {
        break;
      }
    }
  }
  x_GLF_color = c;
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
ERROR: 0:94: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:94: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



