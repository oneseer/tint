SKIP: FAILED

#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  int arg_0;
} sb_rw;

void atomicStore_d1e9a6() {
  (atomicExchange(sb_rw.arg_0, 1, 0));
}

void fragment_main() {
  atomicStore_d1e9a6();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:10: 'atomicExchange' : no matching overloaded function found 
ERROR: 0:10: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



#version 310 es
precision mediump float;


layout (binding = 0) buffer SB_RW_1 {
  int arg_0;
} sb_rw;

void atomicStore_d1e9a6() {
  (atomicExchange(sb_rw.arg_0, 1, 0));
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main() {
  atomicStore_d1e9a6();
  return;
}
void main() {
  compute_main();
}


Error parsing GLSL shader:
ERROR: 0:10: 'atomicExchange' : no matching overloaded function found 
ERROR: 0:10: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



