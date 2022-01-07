vk-gl-cts/graphicsfuzz/uninit-element-cast-in-loop/0-opt.wgsl:31:3 warning: code is unreachable
  return;
  ^^^^^^

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_5;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float x_30 = 0.0f;
  float x_32_phi = 0.0f;
  x_32_phi = 0.0f;
  while (true) {
    float x_33_phi = 0.0f;
    x_33_phi = x_32_phi;
    float x_33 = x_33_phi;
    float x_39 = x_5.injectionSwitch.x;
    float x_41 = x_5.injectionSwitch.y;
    if ((x_39 < x_41)) {
      x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
      return;
    } else {
      {
        x_32_phi = x_33;
      }
      continue;
    }
    {
      x_32_phi = x_33;
    }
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


