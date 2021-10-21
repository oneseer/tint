SKIP: FAILED

#version 310 es
precision mediump float;

Texture2D<float4> x_2;
SamplerState x_3;

void main_1() {
  vec4 var_1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 x_22 = x_2.Sample(x_3, vec2(0.0f, 0.0f));
  vec4 x_26 = x_2.Sample(x_3, vec2(0.0f, 0.0f));
  var_1 = (x_22 + x_26);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: 0:4: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



