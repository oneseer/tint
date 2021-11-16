SKIP: FAILED

#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  uint arg_0;
} sb_rw;

void atomicCompareExchangeWeak_6673da() {
  uvec2 res = atomicCompSwap(sb_rw.arg_0, 1u, 1u);
}

void fragment_main() {
  atomicCompareExchangeWeak_6673da();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:10: '=' :  cannot convert from ' global mediump uint' to ' temp mediump 2-component vector of uint'
ERROR: 0:10: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  uint arg_0;
} sb_rw;

void atomicCompareExchangeWeak_6673da() {
  uvec2 res = atomicCompSwap(sb_rw.arg_0, 1u, 1u);
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main() {
  atomicCompareExchangeWeak_6673da();
  return;
}
void main() {
  compute_main();
}


Error parsing GLSL shader:
ERROR: 0:10: '=' :  cannot convert from ' global highp uint' to ' temp highp 2-component vector of uint'
ERROR: 0:10: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



