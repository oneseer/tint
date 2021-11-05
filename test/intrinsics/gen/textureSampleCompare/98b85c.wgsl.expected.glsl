SKIP: FAILED

#version 310 es
precision mediump float;

Texture2DArray arg_0;
SamplerComparisonState arg_1;

void textureSampleCompare_98b85c() {
  float res = arg_0.SampleCmp(arg_1, vec3(0.0f, 0.0f, float(1)), 1.0f, ivec2(0, 0));
}

void fragment_main() {
  textureSampleCompare_98b85c();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



