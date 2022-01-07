#version 310 es
precision mediump float;

struct result {
  int res0;
  int res1;
  int res2;
};
struct block0 {
  int data0;
};
struct block1 {
  int data1;
};
struct block2 {
  int data2;
};

layout (binding = 3) buffer result_1 {
  int res0;
  int res1;
  int res2;
} x_4;
layout (binding = 0) uniform block0_1 {
  int data0;
} x_6;
layout (binding = 1) uniform block1_1 {
  int data1;
} x_8;
layout (binding = 2) uniform block2_1 {
  int data2;
} x_10;

void main_1() {
  int x_25 = x_6.data0;
  x_4.res0 = x_25;
  int x_28 = x_8.data1;
  x_4.res1 = x_28;
  int x_31 = x_10.data2;
  x_4.res2 = x_31;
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


