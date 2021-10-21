SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  float quarter;
};

uniform buf0 x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 N = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 I = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 Nref = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 v = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  N = vec4(1.0f, 2.0f, 3.0f, 4.0f);
  float x_44 = x_7.quarter;
  I = vec4(4.0f, 87.589996338f, x_44, 92.510002136f);
  Nref = vec4(17.049999237f, -6.099999905f, 4329.370605469f, 2.700000048f);
  v = faceforward(N, I, Nref);
  if (all((v == vec4(-1.0f, -2.0f, -3.0f, -4.0f)))) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_1 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_GLF_color);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


Error parsing GLSL shader:
ERROR: 0:21: 'all' : no matching overloaded function found 
ERROR: 0:21: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



