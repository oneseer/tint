#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_7;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int i = 0;
  int i_1 = 0;
  int i_2 = 0;
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  i = 0;
  float x_35 = x_7.injectionSwitch.y;
  if ((x_35 < 0.0f)) {
  } else {
    bool x_42 = false;
    float x_41 = tint_symbol.y;
    x_42 = (x_41 < -1.0f);
    if (x_42) {
    } else {
      while (true) {
        if ((i >= 256)) {
          break;
        }
        while (true) {
          i_1 = 0;
          {
            for(; (i_1 < 1); i_1 = (i_1 + 1)) {
              if (x_42) {
                i_2 = 0;
                {
                  for(; (i_2 < 1); i_2 = (i_2 + 1)) {
                  }
                }
                continue;
              }
              return;
            }
          }
          {
            if (false) {
            } else {
              break;
            }
          }
        }
        {
          if (false) {
          } else {
            break;
          }
        }
      }
    }
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_4 {
  vec4 tint_symbol_2;
};
struct tint_symbol_5 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_1_inner(vec4 tint_symbol_2) {
  tint_symbol = tint_symbol_2;
  main_1();
  main_out tint_symbol_6 = main_out(x_GLF_color);
  return tint_symbol_6;
}

tint_symbol_5 tint_symbol_1(tint_symbol_4 tint_symbol_3) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_3.tint_symbol_2);
  tint_symbol_5 wrapper_result = tint_symbol_5(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_4 inputs;
  inputs.tint_symbol_2 = gl_FragCoord;
  tint_symbol_5 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


