#version 310 es
precision mediump float;

vec4 final_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 frag_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  final_color = frag_color;
  return;
}

struct main_out {
  vec4 final_color_1;
};
struct tint_symbol_2 {
  vec4 frag_color_param;
};
struct tint_symbol_3 {
  vec4 final_color_1;
};

main_out tint_symbol_inner(vec4 frag_color_param) {
  frag_color = frag_color_param;
  main_1();
  main_out tint_symbol_4 = main_out(final_color);
  return tint_symbol_4;
}

tint_symbol_3 tint_symbol(tint_symbol_2 tint_symbol_1) {
  main_out inner_result = tint_symbol_inner(tint_symbol_1.frag_color_param);
  tint_symbol_3 wrapper_result = tint_symbol_3(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.final_color_1 = inner_result.final_color_1;
  return wrapper_result;
}
in vec4 frag_color_param;
out vec4 final_color_1;
void main() {
  tint_symbol_2 inputs;
  inputs.frag_color_param = frag_color_param;
  tint_symbol_3 outputs;
  outputs = tint_symbol(inputs);
  final_color_1 = outputs.final_color_1;
}


