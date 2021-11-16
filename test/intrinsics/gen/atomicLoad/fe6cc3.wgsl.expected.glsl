SKIP: FAILED

#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  uint arg_0;
} sb_rw;

void atomicLoad_fe6cc3() {
  uint res = atomicOr(sb_rw.arg_0, 0);
}

void fragment_main() {
  atomicLoad_fe6cc3();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:10: 'atomicOr' : no matching overloaded function found 
ERROR: 0:10: '=' :  cannot convert from ' const float' to ' temp mediump uint'
ERROR: 0:10: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  uint arg_0;
} sb_rw;

void atomicLoad_fe6cc3() {
  uint res = atomicOr(sb_rw.arg_0, 0);
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main() {
  atomicLoad_fe6cc3();
  return;
}
void main() {
  compute_main();
}


Error parsing GLSL shader:
ERROR: 0:10: 'atomicOr' : no matching overloaded function found 
ERROR: 0:10: '=' :  cannot convert from ' const float' to ' temp highp uint'
ERROR: 0:10: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



