SKIP: FAILED

#version 310 es
precision mediump float;

vec4 outColor = vec4(0.0f, 0.0f, 0.0f, 0.0f);
float tint_symbol = 0.0f;
vec4 tint_symbol_1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  outColor = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  float x_20 = tint_symbol_1.z;
  tint_symbol = x_20;
  return;
}

struct main_out {
  vec4 outColor_1;
  float gl_FragDepth_1;
};
struct tint_symbol_4 {
  vec4 gl_FragCoord_param;
};
struct tint_symbol_5 {
  vec4 outColor_1;
  float gl_FragDepth_1;
};

main_out tint_symbol_2_inner(vec4 gl_FragCoord_param) {
  tint_symbol_1 = gl_FragCoord_param;
  main_1();
  main_out tint_symbol_6 = main_out(outColor, tint_symbol);
  return tint_symbol_6;
}

tint_symbol_5 tint_symbol_2(tint_symbol_4 tint_symbol_3) {
  main_out inner_result = tint_symbol_2_inner(tint_symbol_3.gl_FragCoord_param);
  tint_symbol_5 wrapper_result = tint_symbol_5(vec4(0.0f, 0.0f, 0.0f, 0.0f), 0.0f);
  wrapper_result.outColor_1 = inner_result.outColor_1;
  wrapper_result.gl_FragDepth_1 = inner_result.gl_FragDepth_1;
  return wrapper_result;
}
out vec4 outColor_1;
void main() {
  tint_symbol_4 inputs;
  inputs.gl_FragCoord_param = gl_Position;
  tint_symbol_5 outputs;
  outputs = tint_symbol_2(inputs);
  outColor_1 = outputs.outColor_1;
  gl_FragDepth = outputs.gl_FragDepth_1;
}


Error parsing GLSL shader:
ERROR: 0:27: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:27: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



