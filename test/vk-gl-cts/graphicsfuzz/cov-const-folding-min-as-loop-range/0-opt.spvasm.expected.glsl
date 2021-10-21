SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  int zero;
};

uniform buf0 x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int highSigned = 0;
  uint highUnsigned = 0u;
  int i = 0;
  int data[2] = int[2](0, 0);
  uint i_1 = 0u;
  bool x_78 = false;
  bool x_79_phi = false;
  highSigned = 1;
  highUnsigned = 2u;
  i = 0;
  while (true) {
    int x_42 = i;
    int x_43 = highSigned;
    int x_46 = x_8.zero;
    if ((x_42 < (min(10, x_43) + x_46))) {
    } else {
      break;
    }
    data[i] = 5;
    {
      i = (i + 1);
    }
  }
  i_1 = 1u;
  while (true) {
    uint x_58 = i_1;
    uint x_59 = highUnsigned;
    int x_62 = x_8.zero;
    if ((x_58 < (min(10u, x_59) + asuint(x_62)))) {
    } else {
      break;
    }
    data[i_1] = 6;
    {
      i_1 = (i_1 + asuint(1));
    }
  }
  int x_72 = data[0];
  bool x_73 = (x_72 == 5);
  x_79_phi = x_73;
  if (x_73) {
    int x_77 = data[1];
    x_78 = (x_77 == 6);
    x_79_phi = x_78;
  }
  if (x_79_phi) {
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
ERROR: 0:40: 'asuint' : no matching overloaded function found 
ERROR: 0:40: '+' :  wrong operand types: no operation '+' exists that takes a left-hand operand of type ' global mediump uint' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:40: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



