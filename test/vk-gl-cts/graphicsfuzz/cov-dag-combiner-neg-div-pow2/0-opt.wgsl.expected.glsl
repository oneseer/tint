#version 310 es
precision mediump float;

struct buf1 {
  int ten;
};
struct buf0 {
  int minusEight;
};

layout (binding = 1) uniform buf1_1 {
  int ten;
} x_8;
layout (binding = 0) uniform buf0_1 {
  int minusEight;
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int b = 0;
  int i = 0;
  a = 0;
  b = 0;
  i = 0;
  while (true) {
    int x_36 = i;
    int x_38 = x_8.ten;
    if ((x_36 < x_38)) {
    } else {
      break;
    }
    if ((a > 5)) {
      break;
    }
    int x_46 = x_10.minusEight;
    a = (a + (x_46 / -4));
    b = (b + 1);
    {
      i = (i + 1);
    }
  }
  if ((b == 3)) {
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


