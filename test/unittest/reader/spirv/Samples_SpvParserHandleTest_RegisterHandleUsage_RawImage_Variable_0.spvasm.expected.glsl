SKIP: FAILED

#version 310 es
precision mediump float;

Texture1D<float4> x_20;

void main_1() {
  vec4 x_125 = x_20.Load(ivec2(int(1u), 0));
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
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



