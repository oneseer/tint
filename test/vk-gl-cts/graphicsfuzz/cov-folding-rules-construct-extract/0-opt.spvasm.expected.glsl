#version 310 es
precision mediump float;

struct buf0 {
  vec2 twoandthree;
};

layout (binding = 0) uniform buf0_1 {
  vec2 twoandthree;
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec2 a = vec2(0.0f, 0.0f);
  vec2 b = vec2(0.0f, 0.0f);
  bool x_46 = false;
  bool x_47_phi = false;
  vec2 x_32 = x_6.twoandthree;
  a = x_32;
  float x_34 = a.x;
  b = vec2(x_34, clamp(a, vec2(1.0f, 1.0f), vec2(1.0f, 1.0f)).y);
  float x_40 = b.x;
  bool x_41 = (x_40 == 2.0f);
  x_47_phi = x_41;
  if (x_41) {
    float x_45 = b.y;
    x_46 = (x_45 == 1.0f);
    x_47_phi = x_46;
  }
  if (x_47_phi) {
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


