#version 310 es
precision mediump float;

struct block0 {
  vec4 data;
};

layout (binding = 1) buffer block0_1 {
  vec4 data;
} x_4;

void main_1() {
  x_4.data = vec4(1.0f, 2.0f, 3.0f, 4.0f);
  return;
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


