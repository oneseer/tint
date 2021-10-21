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
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
};

uniform buf0 x_7;
uniform buf1 x_11;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float a = 0.0f;
  float b = 0.0f;
  int i = 0;
  int i_1 = 0;
  int i_2 = 0;
  int i_3 = 0;
  int i_4 = 0;
  int i_5 = 0;
  int i_6 = 0;
  int i_7 = 0;
  int i_8 = 0;
  int i_9 = 0;
  int i_10 = 0;
  float x_104 = x_7.x_GLF_uniform_float_values[0].el;
  a = x_104;
  float x_106 = x_7.x_GLF_uniform_float_values[1].el;
  b = x_106;
  int x_24 = x_11.x_GLF_uniform_int_values[1].el;
  i = x_24;
  while (true) {
    int x_25 = i;
    int x_26 = x_11.x_GLF_uniform_int_values[0].el;
    if ((x_25 < x_26)) {
    } else {
      break;
    }
    int x_27 = x_11.x_GLF_uniform_int_values[1].el;
    i_1 = x_27;
    while (true) {
      int x_28 = i_1;
      int x_29 = x_11.x_GLF_uniform_int_values[0].el;
      if ((x_28 < x_29)) {
      } else {
        break;
      }
      int x_30 = x_11.x_GLF_uniform_int_values[1].el;
      i_2 = x_30;
      while (true) {
        int x_31 = i_2;
        int x_32 = x_11.x_GLF_uniform_int_values[0].el;
        if ((x_31 < x_32)) {
        } else {
          break;
        }
        int x_33 = x_11.x_GLF_uniform_int_values[2].el;
        i_3 = x_33;
        while (true) {
          int x_34 = i_3;
          int x_35 = x_11.x_GLF_uniform_int_values[0].el;
          if ((x_34 < x_35)) {
          } else {
            break;
          }
          int x_36 = x_11.x_GLF_uniform_int_values[2].el;
          i_4 = x_36;
          while (true) {
            int x_37 = i_4;
            int x_38 = x_11.x_GLF_uniform_int_values[0].el;
            if ((x_37 < x_38)) {
            } else {
              break;
            }
            int x_39 = x_11.x_GLF_uniform_int_values[1].el;
            i_5 = x_39;
            while (true) {
              int x_40 = i_5;
              int x_41 = x_11.x_GLF_uniform_int_values[0].el;
              if ((x_40 < x_41)) {
              } else {
                break;
              }
              int x_42 = x_11.x_GLF_uniform_int_values[1].el;
              i_6 = x_42;
              while (true) {
                int x_43 = i_6;
                int x_44 = x_11.x_GLF_uniform_int_values[0].el;
                if ((x_43 < x_44)) {
                } else {
                  break;
                }
                int x_45 = x_11.x_GLF_uniform_int_values[1].el;
                i_7 = x_45;
                while (true) {
                  int x_46 = i_7;
                  int x_47 = x_11.x_GLF_uniform_int_values[0].el;
                  if ((x_46 < x_47)) {
                  } else {
                    break;
                  }
                  int x_48 = x_11.x_GLF_uniform_int_values[1].el;
                  i_8 = x_48;
                  while (true) {
                    int x_49 = i_8;
                    int x_50 = x_11.x_GLF_uniform_int_values[0].el;
                    if ((x_49 < x_50)) {
                    } else {
                      break;
                    }
                    int x_51 = x_11.x_GLF_uniform_int_values[1].el;
                    i_9 = x_51;
                    while (true) {
                      int x_52 = i_9;
                      int x_53 = x_11.x_GLF_uniform_int_values[0].el;
                      if ((x_52 < x_53)) {
                      } else {
                        break;
                      }
                      int x_54 = x_11.x_GLF_uniform_int_values[1].el;
                      i_10 = x_54;
                      while (true) {
                        int x_55 = i_10;
                        int x_56 = x_11.x_GLF_uniform_int_values[0].el;
                        if ((x_55 < x_56)) {
                        } else {
                          break;
                        }
                        float x_196 = x_7.x_GLF_uniform_float_values[1].el;
                        a = x_196;
                        float x_198 = tint_symbol.y;
                        float x_200 = x_7.x_GLF_uniform_float_values[1].el;
                        if ((x_198 > x_200)) {
                          break;
                        }
                        {
                          i_10 = (i_10 + 1);
                        }
                      }
                      {
                        i_9 = (i_9 + 1);
                      }
                    }
                    {
                      i_8 = (i_8 + 1);
                    }
                  }
                  {
                    i_7 = (i_7 + 1);
                  }
                }
                {
                  i_6 = (i_6 + 1);
                }
              }
              {
                i_5 = (i_5 + 1);
              }
            }
            {
              i_4 = (i_4 + 1);
            }
          }
          {
            i_3 = (i_3 + 1);
          }
        }
        {
          i_2 = (i_2 + 1);
        }
      }
      {
        i_1 = (i_1 + 1);
      }
    }
    b = (b + 1.0f);
    {
      i = (i + 1);
    }
  }
  x_GLF_color = vec4(b, a, a, b);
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
ERROR: 0:205: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:205: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



