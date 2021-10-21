SKIP: FAILED

#version 310 es
precision mediump float;

vec4 result = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float x_19 = tint_symbol.x;
  float x_23 = tint_symbol.y;
  result = vec4((floor(x_19) / 255.0f), (floor(x_23) / 255.0f), 0.0f, 0.0f);
  return;
}

struct main_out {
  vec4 result_1;
};
struct tint_symbol_3 {
  vec4 gl_FragCoord_param;
};
struct tint_symbol_4 {
  vec4 result_1;
};

main_out tint_symbol_1_inner(vec4 gl_FragCoord_param) {
  tint_symbol = gl_FragCoord_param;
  main_1();
  main_out tint_symbol_5 = main_out(result);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.gl_FragCoord_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.result_1 = inner_result.result_1;
  return wrapper_result;
}
out vec4 result_1;
void main() {
  tint_symbol_3 inputs;
  inputs.gl_FragCoord_param = gl_Position;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  result_1 = outputs.result_1;
}


Error parsing GLSL shader:
ERROR: 0:24: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:24: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



