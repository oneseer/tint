SKIP: FAILED

#version 310 es
precision mediump float;

TextureCubeArray arg_0;
SamplerState arg_1;

void textureSample_c2f4e8() {
  float res = arg_0.Sample(arg_1, vec4(0.0f, 0.0f, 0.0f, float(1))).x;
}

void fragment_main() {
  textureSample_c2f4e8();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



