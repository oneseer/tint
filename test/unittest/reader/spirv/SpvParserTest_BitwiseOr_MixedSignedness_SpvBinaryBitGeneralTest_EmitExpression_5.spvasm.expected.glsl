SKIP: FAILED

#version 310 es
precision mediump float;

void main_1() {
  ivec2 x_1 = asint((uvec2(10u, 20u) | asuint(ivec2(40, 30))));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: 0:5: 'asuint' : no matching overloaded function found 
ERROR: 0:5: '|' :  wrong operand types: no operation '|' exists that takes a left-hand operand of type ' const 2-component vector of uint' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:5: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



