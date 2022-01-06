#version 310 es
precision mediump float;

struct buf0 {
  float zero;
};

layout (binding = 0) uniform buf0_1 {
  float zero;
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int merge_() {
  float x_40 = x_6.zero;
  if ((x_40 < 0.0f)) {
    return 0;
  }
  return 0;
}

void main_1() {
  int res = 0;
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  while (true) {
    float x_32 = x_6.zero;
    switch(int(x_32)) {
      case 0: {
        return;
        break;
      }
      default: {
        break;
      }
    }
    {
      if (false) {
      } else {
        break;
      }
    }
  }
  int x_8 = merge_();
  res = x_8;
  float x_36 = float(res);
  x_GLF_color = vec4(x_36, x_36, x_36, x_36);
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


