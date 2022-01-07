vk-gl-cts/graphicsfuzz/cov-const-folding-sinh-inf/0-opt.wgsl:15:21 warning: use of deprecated intrinsic
  let x_30 : bool = isInf(x_29);
                    ^^^^^

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f = 0.0f;
  bool x_38 = false;
  bool x_39_phi = false;
  f = sinh(724.322021484f);
  bool x_30 = isinf(f);
  x_39_phi = x_30;
  if (!(x_30)) {
    float x_35 = x_6.injectionSwitch.x;
    float x_37 = x_6.injectionSwitch.y;
    x_38 = (x_35 < x_37);
    x_39_phi = x_38;
  }
  if (x_39_phi) {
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


