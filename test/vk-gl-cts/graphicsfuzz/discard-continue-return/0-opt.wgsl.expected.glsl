vk-gl-cts/graphicsfuzz/discard-continue-return/0-opt.wgsl:23:9 warning: code is unreachable
        continue;
        ^^^^^^^^

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  while (true) {
    bool x_46_phi = false;
    while (true) {
      float x_37 = tint_symbol.x;
      if ((x_37 < 0.0f)) {
        float x_42 = x_6.injectionSwitch.y;
        if ((1.0f > x_42)) {
          discard;
        } else {
          {
            x_46_phi = false;
            if (false) {
            } else {
              break;
            }
          }
          continue;
        }
        {
          x_46_phi = false;
          if (false) {
          } else {
            break;
          }
        }
        continue;
      }
      x_46_phi = true;
      break;
      {
        x_46_phi = false;
        if (false) {
        } else {
          break;
        }
      }
    }
    if (x_46_phi) {
      break;
    }
    break;
  }
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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


