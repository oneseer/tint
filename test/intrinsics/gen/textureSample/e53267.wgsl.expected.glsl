SKIP: FAILED

#version 310 es
precision mediump float;

TextureCube<float4> arg_0;
SamplerState arg_1;

void textureSample_e53267() {
  vec4 res = arg_0.Sample(arg_1, vec3(0.0f, 0.0f, 0.0f));
}

void fragment_main() {
  textureSample_e53267();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



