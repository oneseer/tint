SKIP: FAILED

#version 310 es
precision mediump float;

struct SB_RW {
  int arg_0;
};

SB_RW sb_rw;

void atomicExchange_f2e22f() {
  int atomic_result = 0;
  InterlockedExchange(sb_rw.arg_0, 1, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicExchange_f2e22f();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:12: 'InterlockedExchange' : no matching overloaded function found 
ERROR: 0:12: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



#version 310 es
precision mediump float;

struct SB_RW {
  int arg_0;
};

SB_RW sb_rw;

void atomicExchange_f2e22f() {
  int atomic_result = 0;
  InterlockedExchange(sb_rw.arg_0, 1, atomic_result);
  int res = atomic_result;
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main() {
  atomicExchange_f2e22f();
  return;
}
void main() {
  compute_main();
}


Error parsing GLSL shader:
ERROR: 0:12: 'InterlockedExchange' : no matching overloaded function found 
ERROR: 0:12: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



