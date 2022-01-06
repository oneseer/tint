#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_6;

void main_1() {
  int j = 0;
  float x_41 = 0.0f;
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  while (true) {
    float x_32 = x_6.injectionSwitch.x;
    j = int(x_32);
    while (true) {
      if ((j < 2)) {
      } else {
        break;
      }
      return;
    }
    {
      x_41 = x_6.injectionSwitch.y;
      if ((0.0f > x_41)) {
      } else {
        break;
      }
    }
  }
  int x_43 = int(x_41);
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


