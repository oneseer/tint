SKIP: FAILED

#version 310 es
precision mediump float;

TextureCubeArray arg_0;
SamplerComparisonState arg_1;

void textureSampleCompare_a3ca7e() {
  float res = arg_0.SampleCmp(arg_1, vec4(0.0f, 0.0f, 0.0f, float(1)), 1.0f);
}

void fragment_main() {
  textureSampleCompare_a3ca7e();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



