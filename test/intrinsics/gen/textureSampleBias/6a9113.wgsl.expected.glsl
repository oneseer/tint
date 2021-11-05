SKIP: FAILED

#version 310 es
precision mediump float;

Texture2D<float4> arg_0;
SamplerState arg_1;

void textureSampleBias_6a9113() {
  vec4 res = arg_0.SampleBias(arg_1, vec2(0.0f, 0.0f), 1.0f);
}

void fragment_main() {
  textureSampleBias_6a9113();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



