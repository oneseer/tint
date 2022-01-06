vk-gl-cts/spirv_assembly/instruction/terminate_invocation/no_image_atomic/0-opt.wgsl:18:3 warning: integral user-defined vertex outputs must have a flat interpolation attribute
  x_4_1 : i32;
  ^^^^^

#version 310 es
precision mediump float;

vec3 x_2 = vec3(0.0f, 0.0f, 0.0f);
int x_3 = 0;
int x_4 = 0;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  tint_symbol = vec4(x_2, 1.0f);
  x_4 = x_3;
  return;
}

struct main_out {
  int x_4_1;
  vec4 tint_symbol;
};
struct tint_symbol_3 {
  vec3 x_2_param;
  int x_3_param;
};
struct tint_symbol_4 {
  int x_4_1;
  vec4 tint_symbol;
};

main_out tint_symbol_1_inner(vec3 x_2_param, int x_3_param) {
  x_2 = x_2_param;
  x_3 = x_3_param;
  main_1();
  main_out tint_symbol_5 = main_out(x_4, tint_symbol);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.x_2_param, tint_symbol_2.x_3_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(0, vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_4_1 = inner_result.x_4_1;
  wrapper_result.tint_symbol = inner_result.tint_symbol;
  return wrapper_result;
}
in vec3 x_2_param;
in int x_3_param;
out int x_4_1;
void main() {
  tint_symbol_3 inputs;
  inputs.x_2_param = x_2_param;
  inputs.x_3_param = x_3_param;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  x_4_1 = outputs.x_4_1;
  gl_Position = outputs.tint_symbol;
  gl_Position.y = -gl_Position.y;
}


