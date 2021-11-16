SKIP: FAILED

#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  int arg_0;
} sb_rw;

void atomicCompareExchangeWeak_12871c() {
  ivec2 res = atomicCompSwap(sb_rw.arg_0, 1, 1);
}

void fragment_main() {
  atomicCompareExchangeWeak_12871c();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:10: '=' :  cannot convert from ' global mediump int' to ' temp mediump 2-component vector of int'
ERROR: 0:10: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  int arg_0;
} sb_rw;

void atomicCompareExchangeWeak_12871c() {
  ivec2 res = atomicCompSwap(sb_rw.arg_0, 1, 1);
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main() {
  atomicCompareExchangeWeak_12871c();
  return;
}
void main() {
  compute_main();
}


Error parsing GLSL shader:
ERROR: 0:10: '=' :  cannot convert from ' global highp int' to ' temp highp 2-component vector of int'
ERROR: 0:10: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



