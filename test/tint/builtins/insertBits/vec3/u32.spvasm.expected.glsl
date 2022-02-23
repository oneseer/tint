#version 310 es

void f_1() {
  uvec3 v = uvec3(0u, 0u, 0u);
  uvec3 n = uvec3(0u, 0u, 0u);
  uint offset_1 = 0u;
  uint count = 0u;
  uvec3 x_15 = bitfieldInsert(v, n, int(offset_1), int(count));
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
