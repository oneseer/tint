SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

uniform buf0 x_7;
float gv = 0.0f;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float lv = 0.0f;
  float x_43 = 0.0f;
  int GLF_live5r = 0;
  int GLF_live5_looplimiter6 = 0;
  float x_45 = x_7.injectionSwitch.y;
  if ((1.0f > x_45)) {
    x_43 = abs(gv);
  } else {
    x_43 = 260.0f;
  }
  lv = x_43;
  if ((int(lv) < 250)) {
    if ((int(lv) < 180)) {
      float x_65 = clamp(lv, 1.0f, 1.0f);
    } else {
      float x_67 = tint_symbol.y;
      if ((x_67 < 0.0f)) {
        if ((int(lv) < 210)) {
          while (true) {
            {
              if (true) {
              } else {
                break;
              }
            }
          }
        }
        GLF_live5r = 0;
        while (true) {
          if (true) {
          } else {
            break;
          }
          if ((GLF_live5_looplimiter6 >= 6)) {
            break;
          }
          GLF_live5_looplimiter6 = (GLF_live5_looplimiter6 + 1);
        }
      }
    }
  }
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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
ERROR: 0:69: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:69: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



