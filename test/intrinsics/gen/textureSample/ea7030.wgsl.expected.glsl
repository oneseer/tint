SKIP: FAILED

#version 310 es
precision mediump float;

uniform highp samplerCubeShadow arg_0;


void textureSample_ea7030() {
  float res = texture(arg_0, vec3(0.0f, 0.0f, 0.0f)).x;
}

void fragment_main() {
  textureSample_ea7030();
  return;
}
void main() {
  fragment_main();
}


Error parsing GLSL shader:
ERROR: 0:8: 'texture' : no matching overloaded function found 
ERROR: 0:8: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



