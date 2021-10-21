SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};

uniform buf1 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int idx = 0;
  int a = 0;
  tint_padded_array_element indexable[2] = tint_padded_array_element[2](tint_padded_array_element(0), tint_padded_array_element(0));
  int x_27 = x_6.x_GLF_uniform_int_values[1].el;
  idx = (1 << asuint(x_27));
  int x_30 = x_6.x_GLF_uniform_int_values[1].el;
  int x_32 = x_6.x_GLF_uniform_int_values[0].el;
  int x_34 = idx;
  tint_padded_array_element tint_symbol_2[2] = tint_padded_array_element[2](tint_padded_array_element(x_30), tint_padded_array_element(x_32));
  indexable = tint_symbol_2;
  int x_36 = indexable[x_34].el;
  a = x_36;
  int x_37 = a;
  int x_39 = x_6.x_GLF_uniform_int_values[0].el;
  if ((x_37 == x_39)) {
    int x_45 = x_6.x_GLF_uniform_int_values[0].el;
    int x_48 = x_6.x_GLF_uniform_int_values[1].el;
    int x_51 = x_6.x_GLF_uniform_int_values[1].el;
    int x_54 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_45), float(x_48), float(x_51), float(x_54));
  } else {
    int x_58 = x_6.x_GLF_uniform_int_values[1].el;
    float x_59 = float(x_58);
    x_GLF_color = vec4(x_59, x_59, x_59, x_59);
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
  main_out tint_symbol_3 = main_out(x_GLF_color);
  return tint_symbol_3;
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
ERROR: 0:19: 'asuint' : no matching overloaded function found 
ERROR: 0:19: '<<' :  wrong operand types: no operation '<<' exists that takes a left-hand operand of type ' const int' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:19: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



