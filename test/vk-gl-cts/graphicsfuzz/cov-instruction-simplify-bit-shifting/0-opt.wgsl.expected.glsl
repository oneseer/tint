SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};

uniform buf0 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int x_25 = x_6.x_GLF_uniform_int_values[0].el;
  int x_29 = x_6.x_GLF_uniform_int_values[0].el;
  a = ((1 >> asuint((x_25 << asuint(5)))) >> asuint(x_29));
  if ((a == 1)) {
    int x_37 = x_6.x_GLF_uniform_int_values[1].el;
    int x_40 = x_6.x_GLF_uniform_int_values[0].el;
    int x_43 = x_6.x_GLF_uniform_int_values[0].el;
    int x_46 = x_6.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_37), float(x_40), float(x_43), float(x_46));
  } else {
    float x_50 = float(a);
    x_GLF_color = vec4(x_50, x_50, x_50, x_50);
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
ERROR: 0:18: 'asuint' : no matching overloaded function found 
ERROR: 0:18: '<<' :  wrong operand types: no operation '<<' exists that takes a left-hand operand of type ' temp mediump int' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:18: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



