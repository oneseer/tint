#version 310 es

void f_1() {
  ivec3 v = ivec3(0, 0, 0);
  ivec3 n = ivec3(0, 0, 0);
  uint offset_1 = 0u;
  uint count = 0u;
  ivec3 x_16 = bitfieldInsert(v, n, int(offset_1), int(count));
  return;
}

void f() {
  f_1();
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void main() {
  f();
  return;
}
