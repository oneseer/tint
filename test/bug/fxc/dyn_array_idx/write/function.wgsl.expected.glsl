#version 310 es
precision mediump float;

struct UBO {
  int dynamic_idx;
};

uniform UBO ubo;

struct S {
  int data[64];
};
struct Result {
  int tint_symbol;
};

Result result;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void f() {
  S s = S(int[64](0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
  s.data[ubo.dynamic_idx] = 1;
  result.tint_symbol = s.data[3];
  return;
}
void main() {
  f();
}


