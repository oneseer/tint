#version 310 es
precision mediump float;

struct buf0 {
  int one;
};

layout (binding = 0) uniform buf0_1 {
  int one;
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a[3] = int[3](0, 0, 0);
  int b = 0;
  int c = 0;
  a[0] = 1;
  a[1] = 2;
  a[2] = 3;
  b = 0;
  int x_38 = x_8.one;
  int x_40 = a[x_38];
  c = x_40;
  if ((c > 1)) {
    x_GLF_color = vec4(0.0f, 1.0f, 1.0f, 0.0f);
    b = (b + 1);
  }
  int x_48 = (b + 1);
  b = x_48;
  int x_50_save = clamp(x_48, 0, 2);
  int x_51 = a[x_50_save];
  a[x_50_save] = (x_51 + 1);
  int x_54 = a[2];
  if ((x_54 == 4)) {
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


