#version 310 es
precision mediump float;

void comp_main_1() {
  return;
}

layout(local_size_x = 3, local_size_y = 5, local_size_z = 7) in;
void comp_main() {
  comp_main_1();
  return;
}
void main() {
  comp_main();
}


