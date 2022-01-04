#version 310 es
precision mediump float;

struct buf0 {
  int one;
};

layout (binding = 0) uniform buf0_1 {
  int one;
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int i0 = 0;
  int i1 = 0;
  int i2 = 0;
  int i3 = 0;
  int i4 = 0;
  int i5 = 0;
  int i6 = 0;
  int i7 = 0;
  int i8_1 = 0;
  int i9 = 0;
  a = 0;
  i0 = 0;
  while (true) {
    int x_40 = i0;
    int x_42 = x_7.one;
    if ((x_40 < x_42)) {
    } else {
      break;
    }
    i1 = 0;
    while (true) {
      int x_49 = i1;
      int x_51 = x_7.one;
      if ((x_49 < x_51)) {
      } else {
        break;
      }
      i2 = 0;
      while (true) {
        int x_58 = i2;
        int x_60 = x_7.one;
        if ((x_58 < x_60)) {
        } else {
          break;
        }
        i3 = 0;
        while (true) {
          int x_67 = i3;
          int x_69 = x_7.one;
          if ((x_67 < (x_69 + 2))) {
          } else {
            break;
          }
          i4 = 0;
          while (true) {
            int x_77 = i4;
            int x_79 = x_7.one;
            if ((x_77 < x_79)) {
            } else {
              break;
            }
            i5 = 0;
            while (true) {
              int x_86 = i5;
              int x_88 = x_7.one;
              if ((x_86 < x_88)) {
              } else {
                break;
              }
              while (true) {
                int x_96 = x_7.one;
                if ((x_96 > 0)) {
                } else {
                  break;
                }
                i6 = 0;
                while (true) {
                  int x_103 = i6;
                  int x_105 = x_7.one;
                  if ((x_103 < x_105)) {
                  } else {
                    break;
                  }
                  i7 = 0;
                  while (true) {
                    int x_112 = i7;
                    int x_114 = x_7.one;
                    if ((x_112 < x_114)) {
                    } else {
                      break;
                    }
                    i8_1 = 0;
                    while (true) {
                      int x_121 = i8_1;
                      int x_123 = x_7.one;
                      if ((x_121 < x_123)) {
                      } else {
                        break;
                      }
                      i9 = 0;
                      while (true) {
                        int x_130 = i9;
                        int x_132 = x_7.one;
                        if ((x_130 < x_132)) {
                        } else {
                          break;
                        }
                        a = (a + 1);
                        {
                          i9 = (i9 + 1);
                        }
                      }
                      {
                        i8_1 = (i8_1 + 1);
                      }
                    }
                    {
                      i7 = (i7 + 1);
                    }
                  }
                  {
                    i6 = (i6 + 1);
                  }
                }
                break;
              }
              {
                i5 = (i5 + 1);
              }
            }
            {
              i4 = (i4 + 1);
            }
          }
          {
            i3 = (i3 + 1);
          }
        }
        {
          i2 = (i2 + 1);
        }
      }
      {
        i1 = (i1 + 1);
      }
    }
    {
      i0 = (i0 + 1);
    }
  }
  if ((a == 3)) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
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


