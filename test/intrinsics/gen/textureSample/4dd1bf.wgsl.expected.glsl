SKIP: FAILED

#version 310 es
precision mediump float;

TextureCubeArray<float4> arg_0;
SamplerState arg_1;

void textureSample_4dd1bf() {
  vec4 res = arg_0.Sample(arg_1, vec4(0.0f, 0.0f, 0.0f, float(1)));
}

void fragment_main() {
  textureSample_4dd1bf();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



