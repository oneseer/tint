vk-gl-cts/spirv_assembly/instruction/spirv1p4/hlsl_functionality1/decorate_string/0.wgsl:18:3 warning: integral user-defined vertex outputs must have a flat interpolation attribute
  pos_1 : u32;
  ^^^^^

#version 310 es
precision mediump float;

vec4 position = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uint pos = 0u;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  tint_symbol = position;
  pos = 0u;
  return;
}

struct main_out {
  vec4 tint_symbol;
  uint pos_1;
};
struct tint_symbol_3 {
  vec4 position_param;
};
struct tint_symbol_4 {
  uint pos_1;
  vec4 tint_symbol;
};

main_out tint_symbol_1_inner(vec4 position_param) {
  position = position_param;
  main_1();
  main_out tint_symbol_5 = main_out(tint_symbol, pos);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.position_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(0u, vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.tint_symbol = inner_result.tint_symbol;
  wrapper_result.pos_1 = inner_result.pos_1;
  return wrapper_result;
}
in vec4 position_param;
out uint pos_1;
void main() {
  tint_symbol_3 inputs;
  inputs.position_param = position_param;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  pos_1 = outputs.pos_1;
  gl_Position = outputs.tint_symbol;
  gl_Position.y = -gl_Position.y;
}


