#version 310 es
precision mediump float;

uniform highp samplerCubeShadow arg_0;


void textureSampleCompare_63fb83() {
  float res = texture(arg_0, vec4(0.0f, 0.0f, 0.0f, 1.0f));
}

void fragment_main() {
  textureSampleCompare_63fb83();
  return;
}
void main() {
  fragment_main();
}


