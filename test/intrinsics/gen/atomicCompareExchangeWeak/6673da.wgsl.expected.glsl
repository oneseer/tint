#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  uint arg_0;
} sb_rw;

void atomicCompareExchangeWeak_6673da() {
  uvec2 result;
  uint value = 1u;
  result.x = atomicCompSwap(sb_rw.arg_0, 1u, value);
  result.y = result.x == value ? 1u : 0u;
  uvec2 res = result;
}

void fragment_main() {
  atomicCompareExchangeWeak_6673da();
  return;
}
void main() {
  fragment_main();
}


#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  uint arg_0;
} sb_rw;

void atomicCompareExchangeWeak_6673da() {
  uvec2 result;
  uint value = 1u;
  result.x = atomicCompSwap(sb_rw.arg_0, 1u, value);
  result.y = result.x == value ? 1u : 0u;
  uvec2 res = result;
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main() {
  atomicCompareExchangeWeak_6673da();
  return;
}
void main() {
  compute_main();
}


