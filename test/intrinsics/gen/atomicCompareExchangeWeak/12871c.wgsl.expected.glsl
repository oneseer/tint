#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  int arg_0;
} sb_rw;

void atomicCompareExchangeWeak_12871c() {
  ivec2 result;
  int value = 1;
  result.x = atomicCompSwap(sb_rw.arg_0, 1, value);
  result.y = result.x == value ? 1 : 0;
  ivec2 res = result;
}

void fragment_main() {
  atomicCompareExchangeWeak_12871c();
  return;
}
void main() {
  fragment_main();
}


#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  int arg_0;
} sb_rw;

void atomicCompareExchangeWeak_12871c() {
  ivec2 result;
  int value = 1;
  result.x = atomicCompSwap(sb_rw.arg_0, 1, value);
  result.y = result.x == value ? 1 : 0;
  ivec2 res = result;
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main() {
  atomicCompareExchangeWeak_12871c();
  return;
}
void main() {
  compute_main();
}


