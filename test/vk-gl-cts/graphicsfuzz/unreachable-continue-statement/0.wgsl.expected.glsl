vk-gl-cts/graphicsfuzz/unreachable-continue-statement/0.wgsl:22:7 warning: code is unreachable
      continue;
      ^^^^^^^^

vk-gl-cts/graphicsfuzz/unreachable-continue-statement/0.wgsl:26:3 warning: code is unreachable
  return vec3<f32>(0.0, 0.0, 0.0);
  ^^^^^^

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_7;

vec3 computeColor_() {
  int x_injected_loop_counter = 0;
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  x_injected_loop_counter = 1;
  while (true) {
    float x_38 = x_7.injectionSwitch.x;
    if ((x_38 > 1.0f)) {
      float x_43 = x_7.injectionSwitch.x;
      if ((x_43 > 1.0f)) {
        continue;
      } else {
        continue;
      }
      continue;
    }
    return vec3(1.0f, 1.0f, 1.0f);
  }
  return vec3(0.0f, 0.0f, 0.0f);
}

void main_1() {
  vec3 x_31 = computeColor_();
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


