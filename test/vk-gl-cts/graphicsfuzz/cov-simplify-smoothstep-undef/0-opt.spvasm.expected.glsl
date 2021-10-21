SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  float zero;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f = 0.0f;
  bool x_49 = false;
  bool x_50_phi = false;
  float x_31 = tint_symbol.x;
  f = x_31;
  f = (f + asfloat(0x7fc00000u));
  if (((5.0f / f) == 0.0f)) {
    f = (f + 1.0f);
  }
  bool x_42 = isnan(f);
  x_50_phi = x_42;
  if (!(x_42)) {
    float x_46 = f;
    float x_48 = x_7.zero;
    x_49 = (x_46 != x_48);
    x_50_phi = x_49;
  }
  if (x_50_phi) {
    f = 0.0f;
  }
  if ((f == 0.0f)) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_3 {
  vec4 gl_FragCoord_param;
};
struct tint_symbol_4 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_1_inner(vec4 gl_FragCoord_param) {
  tint_symbol = gl_FragCoord_param;
  main_1();
  main_out tint_symbol_5 = main_out(x_GLF_color);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.gl_FragCoord_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_3 inputs;
  inputs.gl_FragCoord_param = gl_Position;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


Error parsing GLSL shader:
ERROR: 0:18: 'asfloat' : no matching overloaded function found 
ERROR: 0:18: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



