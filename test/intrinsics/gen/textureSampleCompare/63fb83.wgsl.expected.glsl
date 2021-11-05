SKIP: FAILED

#version 310 es
precision mediump float;

TextureCube arg_0;
SamplerComparisonState arg_1;

void textureSampleCompare_63fb83() {
  float res = arg_0.SampleCmp(arg_1, vec3(0.0f, 0.0f, 0.0f), 1.0f);
}

void fragment_main() {
  textureSampleCompare_63fb83();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



