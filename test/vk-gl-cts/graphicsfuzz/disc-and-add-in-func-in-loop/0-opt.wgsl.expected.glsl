vk-gl-cts/graphicsfuzz/disc-and-add-in-func-in-loop/0-opt.wgsl:35:13 warning: code is unreachable
            x_52 = vec4<f32>(0.0, 0.0, 0.0, 0.0);
            ^^^^

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_5;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void x_51() {
  discard;
}

void main_1() {
  while (true) {
    bool x_31 = false;
    bool x_30_phi = false;
    x_30_phi = false;
    while (true) {
      bool x_31_phi = false;
      bool x_30 = x_30_phi;
      while (true) {
        vec4 x_52 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        vec4 x_54 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        vec4 x_55_phi = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        float x_36 = x_5.injectionSwitch.y;
        x_31_phi = x_30;
        if ((x_36 > 0.0f)) {
        } else {
          break;
        }
        while (true) {
          float x_46 = x_5.injectionSwitch.x;
          if ((x_46 > 0.0f)) {
            x_51();
            x_52 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
            x_55_phi = x_52;
            break;
          }
          x_54 = (vec4(1.0f, 0.0f, 0.0f, 1.0f) + vec4(x_46, x_46, x_46, x_46));
          x_55_phi = x_54;
          break;
        }
        x_GLF_color = x_55_phi;
        x_31_phi = true;
        break;
      }
      x_31 = x_31_phi;
      if (x_31) {
        break;
      } else {
        {
          x_30_phi = x_31;
        }
        continue;
      }
      {
        x_30_phi = x_31;
      }
    }
    if (x_31) {
      break;
    }
    break;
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


