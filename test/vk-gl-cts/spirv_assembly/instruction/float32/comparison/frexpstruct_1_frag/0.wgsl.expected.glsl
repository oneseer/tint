vk-gl-cts/spirv_assembly/instruction/float32/comparison/frexpstruct_1_frag/0.wgsl:18:3 warning: integral user-defined vertex outputs must have a flat interpolation attribute
  x_4_1 : u32;
  ^^^^^

#version 310 es
precision mediump float;

vec2 x_3 = vec2(0.0f, 0.0f);
uint x_4 = 0u;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float x_30 = x_3.x;
  float x_36 = x_3.y;
  x_4 = (uint((((x_30 + 1.027777791f) * 18.0f) - 1.0f)) + (uint((((x_36 + 1.027777791f) * 18.0f) - 1.0f)) * 36u));
  vec2 x_43 = x_3;
  tint_symbol = vec4(x_43.x, x_43.y, 0.0f, 1.0f);
  return;
}

struct main_out {
  uint x_4_1;
  vec4 tint_symbol;
};
struct tint_symbol_3 {
  vec2 x_3_param;
};
struct tint_symbol_4 {
  uint x_4_1;
  vec4 tint_symbol;
};

main_out tint_symbol_1_inner(vec2 x_3_param) {
  x_3 = x_3_param;
  main_1();
  main_out tint_symbol_5 = main_out(x_4, tint_symbol);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.x_3_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(0u, vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_4_1 = inner_result.x_4_1;
  wrapper_result.tint_symbol = inner_result.tint_symbol;
  return wrapper_result;
}
in vec2 x_3_param;
out uint x_4_1;
void main() {
  tint_symbol_3 inputs;
  inputs.x_3_param = x_3_param;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  x_4_1 = outputs.x_4_1;
  gl_Position = outputs.tint_symbol;
  gl_Position.y = -gl_Position.y;
}


