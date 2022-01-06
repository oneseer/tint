vk-gl-cts/graphicsfuzz/nested-for-loops-with-return/0-opt.wgsl:21:3 warning: code is unreachable
  return 0.0;
  ^^^^^^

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
struct tint_symbol_4 {
  vec4 tint_symbol_2;
};
struct tint_symbol_5 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_1_inner(vec4 tint_symbol_2) {
  tint_symbol = tint_symbol_2;
  main_1();
  main_out tint_symbol_6 = main_out(x_GLF_color);
  return tint_symbol_6;
}

tint_symbol_5 tint_symbol_1(tint_symbol_4 tint_symbol_3) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_3.tint_symbol_2);
  tint_symbol_5 wrapper_result = tint_symbol_5(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_4 inputs;
  inputs.tint_symbol_2 = gl_FragCoord;
  tint_symbol_5 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


