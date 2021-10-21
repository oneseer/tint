SKIP: FAILED

#version 310 es
precision mediump float;

SamplerComparisonState x_10;
Texture2D x_20;

void main_1() {
  float x_131 = x_20.SampleCmpLevelZero(x_10, (vec3(0.0f, 0.0f, 0.0f).xy / vec3(0.0f, 0.0f, 0.0f).z), 0.200000003f);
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



