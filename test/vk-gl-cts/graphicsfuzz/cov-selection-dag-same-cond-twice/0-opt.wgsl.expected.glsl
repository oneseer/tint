#version 310 es
precision mediump float;

struct buf0 {
  float one;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  float one;
} x_5;

void main_1() {
  bool x_29 = false;
  bool x_30_phi = false;
  x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  float x_23 = x_5.one;
  bool x_24 = (x_23 < 0.0f);
  x_30_phi = x_24;
  if (x_24) {
    float x_28 = x_5.one;
    x_29 = (x_28 < 0.0f);
    x_30_phi = x_29;
  }
  if (x_30_phi) {
    x_GLF_color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
  } else {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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


