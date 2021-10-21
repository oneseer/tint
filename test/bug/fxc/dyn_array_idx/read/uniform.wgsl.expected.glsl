#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct UBO {
  tint_padded_array_element data[4];
  int dynamic_idx;
};

uniform UBO ubo;

struct Result {
  int tint_symbol;
};

Result result;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void f() {
  result.tint_symbol = ubo.data[ubo.dynamic_idx].el;
  return;
}
void main() {
  f();
}


