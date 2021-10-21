SKIP: FAILED

#version 310 es
precision mediump float;

RWTexture1D<float4> x_20;

void main_1() {
  x_20[int(1u)] = vec4(0.0f, 0.0f, 0.0f, 0.0f);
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



