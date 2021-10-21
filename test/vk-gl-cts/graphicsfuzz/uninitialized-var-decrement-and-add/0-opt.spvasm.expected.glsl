SKIP: FAILED

#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float x_30 = 0.0f;
  uint foo = 0u;
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  float x_32 = tint_symbol.x;
  if ((x_32 > -1.0f)) {
    float x_38 = x_GLF_color.x;
    x_30 = x_38;
  } else {
    uint x_7 = (foo - asuint(1));
    foo = x_7;
    x_30 = float((178493u + x_7));
  }
  x_GLF_color.x = x_30;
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
ERROR: 0:16: 'asuint' : no matching overloaded function found 
ERROR: 0:16: '-' :  wrong operand types: no operation '-' exists that takes a left-hand operand of type ' temp mediump uint' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:16: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



