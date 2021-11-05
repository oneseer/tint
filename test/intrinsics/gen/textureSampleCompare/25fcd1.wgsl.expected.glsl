SKIP: FAILED

#version 310 es
precision mediump float;

Texture2D arg_0;
SamplerComparisonState arg_1;

void textureSampleCompare_25fcd1() {
  float res = arg_0.SampleCmp(arg_1, vec2(0.0f, 0.0f), 1.0f, ivec2(0, 0));
}

void fragment_main() {
  textureSampleCompare_25fcd1();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



