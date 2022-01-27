SKIP: FAILED

#version 310 es
precision mediump float;

layout(location = 0) flat out int expect_1_1;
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

main_out tint_symbol_1(vec4 tint_symbol_2) {
  tint_symbol = tint_symbol_2;
  main_1();
  main_out tint_symbol_3 = main_out(expect);
  return tint_symbol_3;
}

void main() {
  main_out inner_result = tint_symbol_1(vec4(gl_FragCoord));
  expect_1_1 = inner_result.expect_1;
  return;
}
Error parsing GLSL shader:
ERROR: 0:4: 'flat/smooth/noperspective' : can't use interpolation qualifier on a fragment output 
ERROR: 0:4: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



