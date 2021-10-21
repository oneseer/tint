SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  int zero;
};

uniform buf0 x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int func_i1_(inout int x) {
  int x_45 = x;
  if ((x_45 == 10)) {
    discard;
  }
  int x_49 = x;
  return x_49;
}

void main_1() {
  int a = 0;
  int b = 0;
  int param = 0;
  int x_37 = 0;
  int x_35_phi = 0;
  a = 0;
  int x_33 = x_9.zero;
  b = x_33;
  x_35_phi = x_33;
  while (true) {
    int x_35 = x_35_phi;
    param = x_35;
    x_37 = func_i1_(param);
    a = x_37;
    int x_36 = (x_35 + 1);
    b = x_36;
    x_35_phi = x_36;
    if ((x_36 < 4)) {
    } else {
      break;
    }
  }
  if ((x_37 == asint(3))) {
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
ERROR: 0:43: 'asint' : no matching overloaded function found 
ERROR: 0:43: '==' :  wrong operand types: no operation '==' exists that takes a left-hand operand of type ' temp mediump int' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:43: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



