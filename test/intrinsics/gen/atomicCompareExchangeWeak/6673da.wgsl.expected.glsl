SKIP: FAILED

#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  uint arg_0;
} sb_rw;

void atomicCompareExchangeWeak_6673da() {
  uint atomic_compare_value = 1u;
  uvec2 res = atomicCompareExchange(sb_rw.arg_0, atomic_compare_value, 1u);
}

void fragment_main() {
  atomicCompareExchangeWeak_6673da();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:11: 'atomicCompareExchange' : no matching overloaded function found 
ERROR: 0:11: '=' :  cannot convert from ' const float' to ' temp mediump 2-component vector of uint'
ERROR: 0:11: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  uint arg_0;
} sb_rw;

void atomicCompareExchangeWeak_6673da() {
  uint atomic_compare_value = 1u;
  uvec2 res = atomicCompareExchange(sb_rw.arg_0, atomic_compare_value, 1u);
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
ERROR: 0:11: 'atomicCompareExchange' : no matching overloaded function found 
ERROR: 0:11: '=' :  cannot convert from ' const float' to ' temp highp 2-component vector of uint'
ERROR: 0:11: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



