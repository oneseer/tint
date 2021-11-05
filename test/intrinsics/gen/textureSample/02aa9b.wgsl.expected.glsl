SKIP: FAILED

#version 310 es
precision mediump float;

Texture2DArray<float4> arg_0;
SamplerState arg_1;

void textureSample_02aa9b() {
  vec4 res = arg_0.Sample(arg_1, vec3(0.0f, 0.0f, float(1)), ivec2(0, 0));
}

void fragment_main() {
  textureSample_02aa9b();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



