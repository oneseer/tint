#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

int GLF_live6tree[10] = int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int GLF_live6search_() {
  int GLF_live6index = 0;
  int GLF_live6currentNode = 0;
  GLF_live6index = 0;
  while (true) {
    if (true) {
    } else {
      break;
    }
    int x_11 = GLF_live6tree[GLF_live6index];
    GLF_live6currentNode = x_11;
    if ((GLF_live6currentNode != 1)) {
      return 1;
    }
    GLF_live6index = 1;
  }
  return 1;
}

void main_1() {
  float x_40 = x_9.injectionSwitch.x;
  if ((x_40 > 1.0f)) {
    int x_13 = GLF_live6search_();
  }
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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


