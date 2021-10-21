SKIP: FAILED

#version 310 es
precision mediump float;

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

float nb_mod_f1_(inout float limit) {
  int x_injected_loop_counter = 0;
  int x_injected_loop_counter_1 = 0;
  float x_37 = limit;
  if ((1.0f >= x_37)) {
    return 1.0f;
  }
  x_injected_loop_counter = 0;
  while (true) {
    bool x_42 = (0 < 2);
    x_injected_loop_counter_1 = 0;
    while (true) {
      bool x_47 = (0 < 1);
      return 1.0f;
    }
  }
  return 0.0f;
}

void main_1() {
  float param = 0.0f;
  float x_34 = tint_symbol.x;
  param = x_34;
  float x_35 = nb_mod_f1_(param);
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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
ERROR: 0:45: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:45: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



