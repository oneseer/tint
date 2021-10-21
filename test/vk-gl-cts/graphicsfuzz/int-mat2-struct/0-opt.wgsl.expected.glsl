SKIP: FAILED

#version 310 es
precision mediump float;

struct S {
  int f1;
  mat2 f2;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  mat2 x_41 = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  int x_6 = 0;
  mat2 x_42 = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  mat2 x_49_phi = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  float x_44 = tint_symbol.x;
  if ((x_44 < 0.0f)) {
    x_42 = mat2(vec2(1.0f, 2.0f), vec2(3.0f, 4.0f));
    x_49_phi = mat2(vec2(1.0f, 2.0f), vec2(3.0f, 4.0f));
  } else {
    x_42 = mat2(vec2(0.5f, -0.5f), vec2(-0.5f, 0.5f));
    x_49_phi = mat2(vec2(0.5f, -0.5f), vec2(-0.5f, 0.5f));
  }
  S x_51 = S(1, transpose(x_49_phi));
  int x_52 = x_51.f1;
  x_6 = x_52;
  x_41 = x_51.f2;
  mat2 x_56 = x_41;
  mat2 x_59 = x_41;
  mat2 x_63 = x_41;
  x_GLF_color = vec4(float(x_52), (x_56[0u].x + x_59[1u].x), (x_63[0u].y + x_41[1u].y), float(x_52));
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
ERROR: 0:46: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:46: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



