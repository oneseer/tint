SKIP: FAILED

#version 310 es
precision mediump float;

shared uint arg_0;

void atomicCompareExchangeWeak_b2ab2c() {
  uint atomic_compare_value = 1u;
  uvec2 res = atomicCompareExchange(arg_0, atomic_compare_value, 1u);
}

struct tint_symbol_1 {
  uint local_invocation_index;
};

void compute_main_inner(uint local_invocation_index) {
  {
    (atomicExchange(arg_0, 0u, 0));
  }
  memoryBarrierShared();
  atomicCompareExchangeWeak_b2ab2c();
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void compute_main(tint_symbol_1 tint_symbol) {
  compute_main_inner(tint_symbol.local_invocation_index);
  return;
}
void main() {
  tint_symbol_1 inputs;
  inputs.local_invocation_index = uint(gl_LocalInvocationIndex);
  compute_main(inputs);
}


Error parsing GLSL shader:
ERROR: 0:8: 'atomicCompareExchange' : no matching overloaded function found 
ERROR: 0:8: '=' :  cannot convert from ' const float' to ' temp highp 2-component vector of uint'
ERROR: 0:8: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



