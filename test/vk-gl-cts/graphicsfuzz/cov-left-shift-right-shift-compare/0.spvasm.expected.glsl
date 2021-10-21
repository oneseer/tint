SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_5;

void main_1() {
  int x_32_phi = 0;
  int x_24 = x_5.x_GLF_uniform_int_values[1].el;
  float x_25 = float(x_24);
  x_GLF_color = vec4(x_25, x_25, x_25, x_25);
  int x_28 = x_5.x_GLF_uniform_int_values[0].el;
  int x_30 = ((x_28 << asuint(x_28)) >> asuint(1));
  x_32_phi = x_24;
  while (true) {
    int x_32 = x_32_phi;
    if ((x_30 < 10)) {
    } else {
      break;
    }
    int x_33 = 0;
    x_33 = (x_32 + 1);
    int x_39 = x_5.x_GLF_uniform_int_values[2].el;
    if ((x_33 == asint(x_39))) {
      float x_43 = float(x_28);
      x_GLF_color = vec4(x_43, x_25, x_25, x_43);
      break;
    }
    {
      x_32_phi = x_33;
    }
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
ERROR: 0:20: 'asuint' : no matching overloaded function found 
ERROR: 0:20: '<<' :  wrong operand types: no operation '<<' exists that takes a left-hand operand of type ' temp mediump int' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:20: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



