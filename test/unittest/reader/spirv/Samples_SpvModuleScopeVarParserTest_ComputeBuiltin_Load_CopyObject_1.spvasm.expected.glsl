SKIP: FAILED

#version 310 es
precision mediump float;

int x_1 = 0;

void main_1() {
  int x_2 = x_1;
  return;
}

struct tint_symbol_2 {
  uint x_1_param;
};

void tint_symbol_inner(uint x_1_param) {
  x_1 = asint(x_1_param);
  main_1();
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol(tint_symbol_2 tint_symbol_1) {
  tint_symbol_inner(tint_symbol_1.x_1_param);
  return;
}
void main() {
  tint_symbol_2 inputs;
  inputs.x_1_param = uint(gl_LocalInvocationIndex);
  tint_symbol(inputs);
}


Error parsing GLSL shader:
ERROR: 0:16: 'asint' : no matching overloaded function found 
ERROR: 0:16: 'assign' :  cannot convert from ' const float' to ' global highp int'
ERROR: 0:16: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



