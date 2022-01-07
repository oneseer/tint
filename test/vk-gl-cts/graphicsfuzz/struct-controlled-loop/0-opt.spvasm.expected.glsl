#version 310 es
precision mediump float;

struct S {
  int f0;
  bvec3 f1;
};
struct buf0 {
  vec2 injectionSwitch;
};

layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  S ll = S(0, bvec3(false, false, false));
  float sums[9] = float[9](0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  S tint_symbol_2 = S(0, bvec3(true, true, true));
  ll = tint_symbol_2;
  while (true) {
    S x_12 = ll;
    float x_45 = x_7.injectionSwitch.y;
    if ((x_12.f0 != int(x_45))) {
    } else {
      break;
    }
    sums[0] = 0.0f;
    {
      S x_13 = ll;
      S x_51_1 = ll;
      x_51_1.f0 = (x_13.f0 + 1);
      ll = x_51_1;
    }
  }
  float x_53 = sums[0];
  vec2 x_54 = vec2(x_53, x_53);
  x_GLF_color = vec4(1.0f, x_54.x, x_54.y, 1.0f);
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
  main_out tint_symbol_3 = main_out(x_GLF_color);
  return tint_symbol_3;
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


