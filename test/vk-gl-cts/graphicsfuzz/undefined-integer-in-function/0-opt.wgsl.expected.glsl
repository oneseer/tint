vk-gl-cts/graphicsfuzz/undefined-integer-in-function/0-opt.wgsl:38:9 warning: code is unreachable
        return 0;
        ^^^^^^

vk-gl-cts/graphicsfuzz/undefined-integer-in-function/0-opt.wgsl:43:5 warning: code is unreachable
    x_11_phi = 0;
    ^^^^^^^^

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_6;

int performPartition_() {
  int GLF_live0i = 0;
  int i = 0;
  int x_11 = 0;
  int x_10_phi = 0;
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  x_10_phi = 0;
  while (true) {
    int x_11_phi = 0;
    int x_10 = x_10_phi;
    bool x_42 = false;
    float x_41 = x_6.injectionSwitch.y;
    x_42 = (x_41 < 0.0f);
    if (x_42) {
      x_11_phi = x_10;
      {
        x_11 = x_11_phi;
        x_10_phi = x_11;
        if (false) {
        } else {
          break;
        }
      }
      continue;
    } else {
      GLF_live0i = 0;
      while (true) {
        bool x_47 = (0 < 1);
        if (x_42) {
          break;
        }
        return 1;
      }
      if (x_42) {
        while (true) {
          return 1;
        }
        return 0;
      }
      x_11_phi = x_10;
      {
        x_11 = x_11_phi;
        x_10_phi = x_11;
        if (false) {
        } else {
          break;
        }
      }
      continue;
    }
    x_11_phi = 0;
    {
      x_11 = x_11_phi;
      x_10_phi = x_11;
      if (false) {
      } else {
        break;
      }
    }
  }
  return x_11;
}

void main_1() {
  int x_9 = performPartition_();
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


