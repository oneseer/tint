SKIP: FAILED

#version 310 es
precision mediump float;

Texture2D<float4> arg_0;
SamplerState arg_1;

void textureSample_7c3baa() {
  vec4 res = arg_0.Sample(arg_1, vec2(0.0f, 0.0f), ivec2(0, 0));
}

void fragment_main() {
  textureSample_7c3baa();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



