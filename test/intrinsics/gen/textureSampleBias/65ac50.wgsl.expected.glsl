SKIP: FAILED

#version 310 es
precision mediump float;

Texture2DArray<float4> arg_0;
SamplerState arg_1;

void textureSampleBias_65ac50() {
  vec4 res = arg_0.SampleBias(arg_1, vec3(0.0f, 0.0f, float(1)), 1.0f, ivec2(0, 0));
}

void fragment_main() {
  textureSampleBias_65ac50();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



