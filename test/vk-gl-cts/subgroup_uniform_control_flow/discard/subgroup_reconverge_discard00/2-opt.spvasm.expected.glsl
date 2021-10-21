SKIP: FAILED

#version 310 es
precision mediump float;

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
int expect = 0;

void main_1() {
  bool inbounds = false;
  bool x_31 = false;
  bool x_32_phi = false;
  float x_24 = tint_symbol.x;
  bool x_25 = (x_24 < 128.0f);
  x_32_phi = x_25;
  if (!(x_25)) {
    float x_30 = tint_symbol.y;
    x_31 = (x_30 < 128.0f);
    x_32_phi = x_31;
  }
  inbounds = x_32_phi;
  expect = (inbounds ? 1 : -1);
  return;
}

struct main_out {
  int expect_1;
};
struct tint_symbol_3 {
  vec4 gl_FragCoord_param;
};
struct tint_symbol_4 {
  int expect_1;
};

main_out tint_symbol_1_inner(vec4 gl_FragCoord_param) {
  tint_symbol = gl_FragCoord_param;
  main_1();
  main_out tint_symbol_5 = main_out(expect);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.gl_FragCoord_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(0);
  wrapper_result.expect_1 = inner_result.expect_1;
  return wrapper_result;
}
out int expect_1;
void main() {
  tint_symbol_3 inputs;
  inputs.gl_FragCoord_param = gl_Position;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  expect_1 = outputs.expect_1;
}


Error parsing GLSL shader:
ERROR: 0:34: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:34: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



