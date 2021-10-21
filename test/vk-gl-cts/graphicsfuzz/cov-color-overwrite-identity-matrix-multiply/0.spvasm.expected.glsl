SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[5];
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float x_33 = tint_symbol.x;
  float x_35 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_33 > x_35)) {
    float x_40 = x_6.x_GLF_uniform_float_values[2].el;
    x_GLF_color = vec4(x_40, x_40, x_40, x_40);
    float x_43 = tint_symbol.y;
    if ((x_43 > x_35)) {
      float x_48 = x_6.x_GLF_uniform_float_values[4].el;
      x_GLF_color = vec4(x_48, x_48, x_48, x_48);
    }
    float x_51 = x_6.x_GLF_uniform_float_values[3].el;
    x_GLF_color = vec4(x_51, x_51, x_51, x_51);
  }
  float x_54 = x_6.x_GLF_uniform_float_values[1].el;
  x_GLF_color = vec4(x_35, x_54, x_54, 10.0f);
  x_GLF_color = (mat4(vec4(x_35, 0.0f, 0.0f, 0.0f), vec4(0.0f, x_35, 0.0f, 0.0f), vec4(0.0f, 0.0f, x_35, 0.0f), vec4(0.0f, 0.0f, 0.0f, x_35)) * x_GLF_color);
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



