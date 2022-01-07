vk-gl-cts/graphicsfuzz/cov-replace-copy-object/0-opt.wgsl:23:3 warning: code is unreachable
  return 0;
  ^^^^^^

#version 310 es
precision mediump float;

struct S {
  int data;
};
struct buf0 {
  int one;
};

layout (binding = 0) uniform buf0_1 {
  int one;
} x_11;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int func_struct_S_i11_i1_(inout S s, inout int x) {
  int x_17 = s.data;
  if ((x_17 == 1)) {
    int x_18 = x;
    int x_19 = s.data;
    return (x_18 + x_19);
  } else {
    int x_21 = x;
    return x_21;
  }
  return 0;
}

void main_1() {
  int a = 0;
  S arr[1] = S[1](S(0));
  int i = 0;
  S param = S(0);
  int param_1 = 0;
  S param_2 = S(0);
  int param_3 = 0;
  a = 0;
  int x_22 = x_11.one;
  arr[0].data = x_22;
  i = 0;
  while (true) {
    int x_23 = i;
    int x_24 = x_11.one;
    if ((x_23 < (5 + x_24))) {
    } else {
      break;
    }
    if (((i % 2) != 0)) {
      S x_74 = arr[0];
      param = x_74;
      param_1 = i;
      int x_29 = func_struct_S_i11_i1_(param, param_1);
      arr[0] = param;
      a = x_29;
    } else {
      S x_78 = arr[0];
      param_2 = x_78;
      param_3 = 1;
      int x_30 = func_struct_S_i11_i1_(param_2, param_3);
      arr[0] = param_2;
      a = x_30;
    }
    {
      i = (i + 1);
    }
  }
  if ((a == 6)) {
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


