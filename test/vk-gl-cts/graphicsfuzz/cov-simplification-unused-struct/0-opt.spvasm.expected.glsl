#version 310 es
precision mediump float;

struct S {
  int arr[2];
};
struct buf0 {
  int one;
};

layout (binding = 0) uniform buf0_1 {
  int one;
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int func_struct_S_i1_2_1_i1_(inout S s, inout int x) {
  int x_16 = x;
  s.arr[1] = (x_16 + 1);
  int x_18 = x_9.one;
  int x_19 = s.arr[x_18];
  int x_20 = x;
  if ((x_19 == x_20)) {
    return -1;
  }
  int x_21 = x;
  return x_21;
}

void main_1() {
  int a = 0;
  int i = 0;
  int j = 0;
  S s_1 = S(int[2](0, 0));
  S param = S(int[2](0, 0));
  int param_1 = 0;
  a = 0;
  i = 0;
  while (true) {
    int x_22 = i;
    int x_23 = x_9.one;
    if ((x_22 < (2 + x_23))) {
    } else {
      break;
    }
    j = 0;
    while (true) {
      int x_25 = j;
      int x_26 = x_9.one;
      if ((x_25 < (3 + x_26))) {
      } else {
        break;
      }
      int x_28 = i;
      int x_29 = j;
      param = s_1;
      param_1 = (x_28 + x_29);
      int x_31 = func_struct_S_i1_2_1_i1_(param, param_1);
      a = (a + x_31);
      {
        j = (j + 1);
      }
    }
    {
      i = (i + 1);
    }
  }
  if ((a == 30)) {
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


