SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

uniform buf0 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float height = 0.0f;
  height = 256.0f;
  float x_40 = x_6.injectionSwitch.y;
  if ((x_40 < 0.0f)) {
    x_GLF_color = lerp(vec4(30.180000305f, 8840.0f, 469.970001221f, 18.239999771f), vec4(9.899999619f, 0.100000001f, 1169.538696289f, 55.790000916f), vec4(7612.9453125f, 797.010986328f, height, 9.0f));
  }
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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
ERROR: 0:16: 'lerp' : no matching overloaded function found 
ERROR: 0:16: 'assign' :  cannot convert from ' const float' to ' global mediump 4-component vector of float'
ERROR: 0:16: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



