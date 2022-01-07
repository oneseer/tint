#version 310 es
precision mediump float;

struct buf0 {
  float two;
};

layout (binding = 0) uniform buf0_1 {
  float two;
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

float func_vf2_(inout vec2 v) {
  float x_42 = x_7.two;
  v.x = x_42;
  float x_45 = v.y;
  if ((x_45 < 1.0f)) {
    return 1.0f;
  }
  return 5.0f;
}

void main_1() {
  float f = 0.0f;
  vec2 param = vec2(0.0f, 0.0f);
  param = vec2(1.0f, 1.0f);
  float x_34 = func_vf2_(param);
  f = x_34;
  if ((f == 5.0f)) {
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


