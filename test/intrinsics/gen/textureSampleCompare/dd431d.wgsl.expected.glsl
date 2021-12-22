#version 310 es
precision mediump float;

uniform highp sampler2DArrayShadow arg_0;


void textureSampleCompare_dd431d() {
  float res = texture(arg_0, vec4(0.0f, 0.0f, float(1), 1.0f));
}

void fragment_main() {
  textureSampleCompare_dd431d();
  return;
}
void main() {
  fragment_main();
}


