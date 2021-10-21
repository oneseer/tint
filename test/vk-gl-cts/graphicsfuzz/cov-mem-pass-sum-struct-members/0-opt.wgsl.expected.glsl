SKIP: FAILED

#version 310 es
precision mediump float;

struct S {
  int a;
  int b;
  int c;
};
struct buf0 {
  int one;
};

uniform buf0 x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int x_43 = 0;
  bool x_44 = false;
  S arr[2] = S[2](S(0, 0, 0), S(0, 0, 0));
  S param = S(0, 0, 0);
  int param_1 = 0;
  while (true) {
    int x_50 = 0;
    x_50 = x_10.one;
    arr[x_50].a = 2;
    int x_53 = arr[1].a;
    if ((x_53 < 1)) {
      x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
      x_44 = true;
      break;
    } else {
      S x_60 = arr[1];
      param = x_60;
      param_1 = (2 + asint(x_50));
      int x_61 = param_1;
      S x_64_1 = param;
      x_64_1.a = x_61;
      param = x_64_1;
      if ((param.a == 2)) {
        S x_71_1 = param;
        x_71_1.a = 9;
        param = x_71_1;
      }
      int x_72 = param_1;
      S x_76_1 = param;
      x_76_1.b = (x_72 + 1);
      param = x_76_1;
      int x_77 = param_1;
      S x_81_1 = param;
      x_81_1.c = (x_77 + 2);
      param = x_81_1;
      if ((param.b == 2)) {
        S x_88_1 = param;
        x_88_1.b = 7;
        param = x_88_1;
      }
      x_43 = ((param.a + param.b) + param.c);
      if ((x_43 == 12)) {
        x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
      } else {
        x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
      }
    }
    x_44 = true;
    break;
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
ERROR: 0:34: 'asint' : no matching overloaded function found 
ERROR: 0:34: '+' :  wrong operand types: no operation '+' exists that takes a left-hand operand of type ' const int' and a right operand of type ' const float' (or there is no acceptable conversion)
ERROR: 0:34: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



