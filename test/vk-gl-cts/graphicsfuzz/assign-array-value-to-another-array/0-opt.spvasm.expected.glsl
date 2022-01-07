#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void func_i1_(inout int x) {
  int a = 0;
  int data[9] = int[9](0, 0, 0, 0, 0, 0, 0, 0, 0);
  int temp[2] = int[2](0, 0);
  int i = 0;
  bool x_95 = false;
  bool x_96_phi = false;
  a = 0;
  data[0] = 5;
  while (true) {
    int x_56 = a;
    int x_57 = x;
    if ((x_56 <= x_57)) {
    } else {
      break;
    }
    if ((a <= 10)) {
      int x_64 = a;
      int x_69 = data[min(a, 0)];
      temp[min(x_64, 1)] = x_69;
      a = (a + 1);
    }
  }
  i = 0;
  {
    for(; (i < 2); i = (i + 1)) {
      int x_80 = i;
      int x_82 = temp[0];
      data[x_80] = (x_82 + i);
    }
  }
  int x_89 = data[0];
  bool x_90 = (x_89 == 5);
  x_96_phi = x_90;
  if (x_90) {
    int x_94 = data[1];
    x_95 = (x_94 == 6);
    x_96_phi = x_95;
  }
  if (x_96_phi) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  }
  return;
}

void main_1() {
  int i_1 = 0;
  int param = 0;
  i_1 = 1;
  {
    for(; (i_1 < 6); i_1 = (i_1 + 1)) {
      param = i_1;
      func_i1_(param);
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


