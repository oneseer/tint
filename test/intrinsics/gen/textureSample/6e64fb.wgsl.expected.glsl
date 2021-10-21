SKIP: FAILED

#version 310 es
precision mediump float;

Texture1D<float4> arg_0;
SamplerState arg_1;

void textureSample_6e64fb() {
  vec4 res = arg_0.Sample(arg_1, 1.0f);
}

void fragment_main() {
  textureSample_6e64fb();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



