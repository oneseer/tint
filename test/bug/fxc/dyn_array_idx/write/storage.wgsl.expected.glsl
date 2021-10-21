#version 310 es
precision mediump float;

struct UBO {
  int dynamic_idx;
};

uniform UBO ubo;

struct Result {
  int tint_symbol;
};

Result result;

struct SSBO {
  int data[4];
};

SSBO ssbo;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void f() {
  ssbo.data[ubo.dynamic_idx] = 1;
  result.tint_symbol = ssbo.data[3];
  return;
}
void main() {
  f();
}


