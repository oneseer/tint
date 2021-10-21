SKIP: FAILED

#version 310 es
precision mediump float;

vec4 color_out = vec4(0.0f, 0.0f, 0.0f, 0.0f);
Texture2D<float4> texture;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 x_19 = tint_symbol;
  vec4 x_22 = texture.Load(ivec3(ivec2(vec2(x_19.x, x_19.y)), 0));
  color_out = x_22;
  return;
}

struct main_out {
  vec4 color_out_1;
};
struct tint_symbol_3 {
  vec4 gl_FragCoord_param;
};
struct tint_symbol_4 {
  vec4 color_out_1;
};

main_out tint_symbol_1_inner(vec4 gl_FragCoord_param) {
  tint_symbol = gl_FragCoord_param;
  main_1();
  main_out tint_symbol_5 = main_out(color_out);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.gl_FragCoord_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.color_out_1 = inner_result.color_out_1;
  return wrapper_result;
}
out vec4 color_out_1;
void main() {
  tint_symbol_3 inputs;
  inputs.gl_FragCoord_param = gl_Position;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  color_out_1 = outputs.color_out_1;
}


Error parsing GLSL shader:
ERROR: 0:5: '' :  syntax error, unexpected IDENTIFIER
ERROR: 1 compilation errors.  No code generated.



