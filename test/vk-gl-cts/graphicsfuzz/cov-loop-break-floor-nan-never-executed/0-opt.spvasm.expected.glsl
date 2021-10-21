SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  int one;
};

uniform buf0 x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int i = 0;
  a = 0;
  i = 0;
  {
    for(; (i < 5); i = (i + 1)) {
      int x_36 = x_7.one;
      if ((x_36 == 0)) {
        if ((floor(asfloat(-4194304)) > 0.0f)) {
          a = -1;
          break;
        }
      }
      a = (a + 1);
    }
  }
  if ((a == 5)) {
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
ERROR: 0:20: 'asfloat' : no matching overloaded function found 
ERROR: 0:20: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



