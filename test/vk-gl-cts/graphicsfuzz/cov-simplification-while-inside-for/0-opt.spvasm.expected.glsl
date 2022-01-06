#version 310 es
precision mediump float;

struct buf0 {
  int one;
};
struct buf1 {
  int zero;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  int one;
} x_6;
layout (binding = 1) uniform buf1_1 {
  int zero;
} x_9;

void main_1() {
  int i = 0;
  vec4 v = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  i = 0;
  while (true) {
    int x_38 = i;
    int x_40 = x_6.one;
    if ((x_38 < x_40)) {
    } else {
      break;
    }
    while (true) {
      int x_48 = x_6.one;
      if ((x_48 == 1)) {
        x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
      }
      {
        if (false) {
        } else {
          break;
        }
      }
    }
    {
      i = (i + 1);
    }
  }
  int x_55 = x_9.zero;
  v.y = float(x_55);
  float x_59 = v.y;
  x_GLF_color.y = x_59;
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


