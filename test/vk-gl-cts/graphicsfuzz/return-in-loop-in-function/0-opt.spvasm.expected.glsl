#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

float f_() {
  int i = 0;
  i = 1;
  {
    for(; (i < 10); i = (i + 1)) {
      if ((float(i) >= 1.0f)) {
        return 1.0f;
      } else {
        continue;
      }
    }
  }
  return 1.0f;
}

void main_1() {
  vec4 c = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int i_1 = 0;
  c = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  i_1 = 0;
  while (true) {
    if ((i_1 < 1)) {
    } else {
      break;
    }
    {
      float x_39 = f_();
      c.x = x_39;
      i_1 = (i_1 + 1);
    }
  }
  x_GLF_color = c;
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


