#version 310 es
precision mediump float;

vec4 color_out = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 color_in = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  color_out = color_in;
  return;
}

struct main_out {
  vec4 color_out_1;
};
struct tint_symbol_2 {
  vec4 color_in_param;
};
struct tint_symbol_3 {
  vec4 color_out_1;
};

main_out tint_symbol_inner(vec4 color_in_param) {
  color_in = color_in_param;
  main_1();
  main_out tint_symbol_4 = main_out(color_out);
  return tint_symbol_4;
}

tint_symbol_3 tint_symbol(tint_symbol_2 tint_symbol_1) {
  main_out inner_result = tint_symbol_inner(tint_symbol_1.color_in_param);
  tint_symbol_3 wrapper_result = tint_symbol_3(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.color_out_1 = inner_result.color_out_1;
  return wrapper_result;
}
in vec4 color_in_param;
out vec4 color_out_1;
void main() {
  tint_symbol_2 inputs;
  inputs.color_in_param = color_in_param;
  tint_symbol_3 outputs;
  outputs = tint_symbol(inputs);
  color_out_1 = outputs.color_out_1;
}


