#version 310 es
precision mediump float;

struct S {
  int x;
  int y;
};
struct buf0 {
  int one;
};

layout (binding = 0) uniform buf0_1 {
  int one;
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void func_struct_S_i1_i11_(inout S arg) {
  arg.y = 1;
  return;
}

void main_1() {
  float a = 0.0f;
  S b[2] = S[2](S(0, 0), S(0, 0));
  S param = S(0, 0);
  a = 5.0f;
  while (true) {
    int x_43 = x_10.one;
    b[x_43].x = 1;
    int x_46 = b[1].x;
    if ((x_46 == 1)) {
      int x_51 = x_10.one;
      if ((x_51 == 1)) {
        break;
      }
      S x_56 = b[1];
      param = x_56;
      func_struct_S_i1_i11_(param);
      b[1] = param;
      int x_61 = b[1].y;
      a = float(x_61);
    }
    a = 0.0f;
    {
      if (false) {
      } else {
        break;
      }
    }
  }
  if ((a == 5.0f)) {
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


