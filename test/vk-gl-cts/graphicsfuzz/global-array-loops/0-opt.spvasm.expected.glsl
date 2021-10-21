SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  float one;
};

uniform buf0 x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  bool x_68 = false;
  int x_29 = 0;
  int x_30 = 0;
  int x_31 = 0;
  int globalNumbers[10] = int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  int x_17 = 0;
  int acc = 0;
  int i_1 = 0;
  int localNumbers[2] = int[2](0, 0);
  int param = 0;
  int x_24 = 0;
  int x_24_phi = 0;
  int x_23_phi = 0;
  acc = 0;
  i_1 = 0;
  x_24_phi = 0;
  x_23_phi = 0;
  while (true) {
    int x_33 = 0;
    int x_92 = 0;
    bool x_76_phi = false;
    int x_34_phi = 0;
    int x_25_phi = 0;
    x_24 = x_24_phi;
    int x_23 = x_23_phi;
    if ((x_23 < 4)) {
    } else {
      break;
    }
    x_68 = false;
    x_76_phi = false;
    while (true) {
      bool x_81 = false;
      int x_32 = 0;
      bool x_81_phi = false;
      int x_32_phi = 0;
      int x_33_phi = 0;
      bool x_90_phi = false;
      bool x_76 = x_76_phi;
      x_30 = 0;
      x_81_phi = x_76;
      x_32_phi = 0;
      while (true) {
        x_81 = x_81_phi;
        x_32 = x_32_phi;
        float x_86 = x_8.one;
        x_33_phi = 0;
        x_90_phi = x_81;
        if ((x_32 < int(x_86))) {
        } else {
          break;
        }
        x_68 = true;
        x_29 = x_32;
        x_33_phi = x_32;
        x_90_phi = true;
        break;
        {
          x_81_phi = false;
          x_32_phi = 0;
        }
      }
      x_33 = x_33_phi;
      bool x_90 = x_90_phi;
      x_34_phi = x_33;
      if (x_90) {
        break;
      }
      x_92 = 0;
      x_68 = true;
      x_29 = x_92;
      x_34_phi = x_92;
      break;
      {
        x_76_phi = false;
      }
    }
    x_31 = x_34_phi;
    int x_93 = x_31;
    int x_22_1[2] = localNumbers;
    x_22_1[1u] = x_93;
    int x_22[2] = x_22_1;
    localNumbers = x_22;
    globalNumbers[0] = 0;
    int x_13 = x_22[1u];
    param = x_13;
    x_17 = 0;
    x_25_phi = 0;
    while (true) {
      int x_25 = x_25_phi;
      if ((x_25 <= x_13)) {
      } else {
        break;
      }
      int x_102_save = x_13;
      int x_18 = globalNumbers[x_102_save];
      if ((x_18 <= 1)) {
        globalNumbers[x_102_save] = 1;
      }
      {
        int x_19 = (x_25 + 1);
        x_17 = x_19;
        x_25_phi = x_19;
      }
    }
    float x_107 = x_8.one;
    int x_14 = globalNumbers[(int(x_107) - 1)];
    int x_15 = asint((x_24 + asint(x_14)));
    acc = x_15;
    {
      int x_16 = (x_23 + 1);
      i_1 = x_16;
      x_24_phi = x_15;
      x_23_phi = x_16;
    }
  }
  if ((x_24 == asint(4))) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 1.0f);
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
ERROR: 0:119: 'asint' : no matching overloaded function found 
ERROR: 0:119: '+' :  wrong operand types: no operation '+' exists that takes a left-hand operand of type ' temp mediump int' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:119: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



