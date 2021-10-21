SKIP: FAILED

#version 310 es
precision mediump float;

int x_4 = 0;
vec4 position = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int x_2 = x_4;
  return;
}

struct main_out {
  vec4 position_1;
};
struct tint_symbol_2 {
  uint x_4_param;
};
struct tint_symbol_3 {
  vec4 position_1;
};

main_out tint_symbol_inner(uint x_4_param) {
  x_4 = asint(x_4_param);
  main_1();
  main_out tint_symbol_4 = main_out(position);
  return tint_symbol_4;
}

tint_symbol_3 tint_symbol(tint_symbol_2 tint_symbol_1) {
  main_out inner_result = tint_symbol_inner(tint_symbol_1.x_4_param);
  tint_symbol_3 wrapper_result = tint_symbol_3(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.position_1 = inner_result.position_1;
  return wrapper_result;
}
void main() {
  tint_symbol_2 inputs;
  inputs.x_4_param = uint(gl_InstanceID);
  tint_symbol_3 outputs;
  outputs = tint_symbol(inputs);
  gl_Position = outputs.position_1;
}


Error parsing GLSL shader:
ERROR: 0:23: 'asint' : no matching overloaded function found 
ERROR: 0:23: 'assign' :  cannot convert from ' const float' to ' global highp int'
ERROR: 0:23: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



