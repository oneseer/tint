SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  int zero;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_5;

void main_1() {
  int x_10[1] = int[1](0);
  int x_9[1] = int[1](0);
  int x_7 = 0;
  int x_11_phi = 0;
  int x_6 = x_5.zero;
  x_9[0] = x_6;
  x_10 = x_9;
  x_7 = x_9[0];
  switch(0u) {
    default: {
      x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
      int x_8 = x_10[0];
      if ((x_8 == asint(x_7))) {
        x_11_phi = 1;
        break;
      }
      x_11_phi = 2;
      break;
    }
  }
  if ((x_11_phi == 1)) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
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
ERROR: 0:24: 'asint' : no matching overloaded function found 
ERROR: 0:24: '==' :  wrong operand types: no operation '==' exists that takes a left-hand operand of type ' temp mediump int' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:24: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



