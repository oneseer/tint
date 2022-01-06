#version 310 es
precision mediump float;

struct buf0 {
  int zero;
};

layout (binding = 0) uniform buf0_1 {
  int zero;
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

float func_() {
  float s = 0.0f;
  int i = 0;
  int j = 0;
  s = 2.0f;
  i = 0;
  while (true) {
    int x_47 = i;
    int x_49 = x_8.zero;
    if ((x_47 < (x_49 + 1))) {
    } else {
      break;
    }
    s = (s + 3.0f);
    j = 0;
    {
      for(; (j < 10); j = (j + 1)) {
        int x_63 = x_8.zero;
        if ((x_63 == 1)) {
          discard;
        }
      }
    }
    {
      i = (i + 1);
    }
  }
  return s;
}

void main_1() {
  vec4 c = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  float x_34 = func_();
  c = vec4(x_34, 0.0f, 0.0f, 1.0f);
  float x_36 = func_();
  if ((x_36 == 5.0f)) {
    x_GLF_color = c;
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


