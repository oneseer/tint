SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};

uniform buf0 x_5;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int x_22 = x_5.x_GLF_uniform_int_values[0].el;
  if (((1 >> asuint(x_22)) > 0)) {
    int x_29 = x_5.x_GLF_uniform_int_values[1].el;
    int x_32 = x_5.x_GLF_uniform_int_values[0].el;
    int x_35 = x_5.x_GLF_uniform_int_values[0].el;
    int x_38 = x_5.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_29), float(x_32), float(x_35), float(x_38));
  } else {
    int x_42 = x_5.x_GLF_uniform_int_values[0].el;
    float x_43 = float(x_42);
    x_GLF_color = vec4(x_43, x_43, x_43, x_43);
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_1 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(x_GLF_color);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


Error parsing GLSL shader:
ERROR: 0:16: 'asuint' : no matching overloaded function found 
ERROR: 0:16: '>>' :  wrong operand types: no operation '>>' exists that takes a left-hand operand of type ' const int' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:16: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



