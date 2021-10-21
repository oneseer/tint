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
  int x_23 = 0;
  int x_27 = 0;
  int x_37 = 0;
  int x_23_phi = 0;
  int x_45_phi = 0;
  x_23_phi = 0;
  while (true) {
    int x_24 = 0;
    x_23 = x_23_phi;
    x_27 = x_5.x_GLF_uniform_int_values[1].el;
    if ((x_23 < (100 - asint(x_27)))) {
    } else {
      break;
    }
    {
      x_24 = asint((x_23 + asint(1)));
      x_23_phi = x_24;
    }
  }
  int x_37_phi = 0;
  int x_40_phi = 0;
  int x_32 = x_5.x_GLF_uniform_int_values[0].el;
  x_45_phi = 1;
  if ((x_32 == 0)) {
    x_37_phi = 1;
    x_40_phi = x_23;
    while (true) {
      int x_41 = 0;
      int x_38 = 0;
      x_37 = x_37_phi;
      int x_40 = x_40_phi;
      if ((x_40 < 100)) {
      } else {
        break;
      }
      {
        x_41 = (x_40 + 1);
        x_38 = asint((x_37 * asint((1 - asint(x_37)))));
        x_37_phi = x_38;
        x_40_phi = x_41;
      }
    }
    x_45_phi = x_37;
  }
  if ((x_45_phi == x_32)) {
    float x_50 = float(x_27);
    float x_51 = float(x_32);
    x_GLF_color = vec4(x_50, x_51, x_51, x_50);
  } else {
    float x_53 = float(x_32);
    x_GLF_color = vec4(x_53, x_53, x_53, x_53);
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
ERROR: 0:25: 'asint' : no matching overloaded function found 
ERROR: 0:25: '-' :  wrong operand types: no operation '-' exists that takes a left-hand operand of type ' const int' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:25: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



