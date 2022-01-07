#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
};

int x_GLF_global_loop_count = 0;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
} x_7;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f = 0.0f;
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
  int i_11 = 0;
  int i_12 = 0;
  int i_13 = 0;
  int i_14 = 0;
  float sum = 0.0f;
  int r = 0;
  x_GLF_global_loop_count = 0;
  float x_53 = x_7.x_GLF_uniform_float_values[1].el;
  f = x_53;
  int x_55 = x_10.x_GLF_uniform_int_values[1].el;
  i = x_55;
  while (true) {
    int x_60 = i;
    int x_62 = x_10.x_GLF_uniform_int_values[0].el;
    if ((x_60 < x_62)) {
    } else {
      break;
    }
    int x_66 = x_10.x_GLF_uniform_int_values[1].el;
    i_1 = x_66;
    while (true) {
      int x_71 = i_1;
      int x_73 = x_10.x_GLF_uniform_int_values[0].el;
      if ((x_71 < x_73)) {
      } else {
        break;
      }
      int x_77 = x_10.x_GLF_uniform_int_values[1].el;
      i_2 = x_77;
      while (true) {
        int x_82 = i_2;
        int x_84 = x_10.x_GLF_uniform_int_values[0].el;
        if ((x_82 < x_84)) {
        } else {
          break;
        }
        int x_88 = x_10.x_GLF_uniform_int_values[1].el;
        i_3 = x_88;
        while (true) {
          int x_93 = i_3;
          int x_95 = x_10.x_GLF_uniform_int_values[0].el;
          if ((x_93 < x_95)) {
          } else {
            break;
          }
          int x_99 = x_10.x_GLF_uniform_int_values[1].el;
          i_4 = x_99;
          while (true) {
            int x_104 = i_4;
            int x_106 = x_10.x_GLF_uniform_int_values[0].el;
            if ((x_104 < x_106)) {
            } else {
              break;
            }
            int x_110 = x_10.x_GLF_uniform_int_values[1].el;
            i_5 = x_110;
            while (true) {
              int x_115 = i_5;
              int x_117 = x_10.x_GLF_uniform_int_values[0].el;
              if ((x_115 < x_117)) {
              } else {
                break;
              }
              int x_121 = x_10.x_GLF_uniform_int_values[1].el;
              i_6 = x_121;
              while (true) {
                int x_126 = i_6;
                int x_128 = x_10.x_GLF_uniform_int_values[0].el;
                if ((x_126 < x_128)) {
                } else {
                  break;
                }
                int x_132 = x_10.x_GLF_uniform_int_values[1].el;
                i_7 = x_132;
                while (true) {
                  int x_137 = i_7;
                  int x_139 = x_10.x_GLF_uniform_int_values[0].el;
                  if ((x_137 < x_139)) {
                  } else {
                    break;
                  }
                  int x_143 = x_10.x_GLF_uniform_int_values[1].el;
                  i_8 = x_143;
                  while (true) {
                    int x_148 = i_8;
                    int x_150 = x_10.x_GLF_uniform_int_values[0].el;
                    if ((x_148 < x_150)) {
                    } else {
                      break;
                    }
                    int x_154 = x_10.x_GLF_uniform_int_values[1].el;
                    i_9 = x_154;
                    while (true) {
                      int x_159 = i_9;
                      int x_161 = x_10.x_GLF_uniform_int_values[0].el;
                      if ((x_159 < x_161)) {
                      } else {
                        break;
                      }
                      int x_165 = x_10.x_GLF_uniform_int_values[1].el;
                      i_10 = x_165;
                      while (true) {
                        int x_170 = i_10;
                        int x_172 = x_10.x_GLF_uniform_int_values[0].el;
                        if ((x_170 < x_172)) {
                        } else {
                          break;
                        }
                        int x_176 = x_10.x_GLF_uniform_int_values[1].el;
                        i_11 = x_176;
                        while (true) {
                          int x_181 = i_11;
                          int x_183 = x_10.x_GLF_uniform_int_values[2].el;
                          if ((x_181 < x_183)) {
                          } else {
                            break;
                          }
                          int x_187 = x_10.x_GLF_uniform_int_values[1].el;
                          i_12 = x_187;
                          while (true) {
                            int x_192 = i_12;
                            int x_194 = x_10.x_GLF_uniform_int_values[0].el;
                            if ((x_192 < x_194)) {
                            } else {
                              break;
                            }
                            int x_198 = x_10.x_GLF_uniform_int_values[1].el;
                            i_13 = x_198;
                            while (true) {
                              int x_203 = i_13;
                              int x_205 = x_10.x_GLF_uniform_int_values[0].el;
                              if ((x_203 < x_205)) {
                              } else {
                                break;
                              }
                              int x_209 = x_10.x_GLF_uniform_int_values[1].el;
                              i_14 = x_209;
                              while (true) {
                                int x_214 = i_14;
                                int x_216 = x_10.x_GLF_uniform_int_values[2].el;
                                if ((x_214 < x_216)) {
                                } else {
                                  break;
                                }
                                while (true) {
                                  x_GLF_global_loop_count = (x_GLF_global_loop_count + 1);
                                  {
                                    int x_225 = x_GLF_global_loop_count;
                                    int x_227 = x_10.x_GLF_uniform_int_values[3].el;
                                    if ((x_225 < (100 - x_227))) {
                                    } else {
                                      break;
                                    }
                                  }
                                }
                                float x_231 = x_7.x_GLF_uniform_float_values[0].el;
                                f = (f + x_231);
                                {
                                  i_14 = (i_14 + 1);
                                }
                              }
                              {
                                i_13 = (i_13 + 1);
                              }
                            }
                            {
                              i_12 = (i_12 + 1);
                            }
                          }
                          {
                            i_11 = (i_11 + 1);
                          }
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
    {
      i = (i + 1);
    }
  }
  float x_265 = x_7.x_GLF_uniform_float_values[1].el;
  sum = x_265;
  int x_267 = x_10.x_GLF_uniform_int_values[1].el;
  r = x_267;
  {
    for(; (x_GLF_global_loop_count < 100); r = (r + 1)) {
      x_GLF_global_loop_count = (x_GLF_global_loop_count + 1);
      sum = (sum + f);
    }
  }
  float x_282 = sum;
  float x_284 = x_7.x_GLF_uniform_float_values[2].el;
  if ((x_282 == x_284)) {
    int x_290 = x_10.x_GLF_uniform_int_values[0].el;
    int x_293 = x_10.x_GLF_uniform_int_values[1].el;
    int x_296 = x_10.x_GLF_uniform_int_values[1].el;
    int x_299 = x_10.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_290), float(x_293), float(x_296), float(x_299));
  } else {
    int x_303 = x_10.x_GLF_uniform_int_values[1].el;
    float x_304 = float(x_303);
    x_GLF_color = vec4(x_304, x_304, x_304, x_304);
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_1 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_GLF_color);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


