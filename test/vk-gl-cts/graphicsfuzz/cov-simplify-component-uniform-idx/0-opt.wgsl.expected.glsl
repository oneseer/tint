#version 310 es
precision mediump float;

struct buf0 {
  int two;
};

layout (binding = 0) uniform buf0_1 {
  int two;
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int i = 0;
  int r = 0;
  i = 0;
  r = 0;
  while (true) {
    int x_35 = r;
    int x_37 = x_7.two;
    if ((x_35 < (x_37 * 4))) {
    } else {
      break;
    }
    int x_41 = r;
    int x_43 = x_7.two;
    i = (i + ivec4(1, 2, 3, 4)[(x_41 / x_43)]);
    {
      r = (r + 2);
    }
  }
  if ((i == 10)) {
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


