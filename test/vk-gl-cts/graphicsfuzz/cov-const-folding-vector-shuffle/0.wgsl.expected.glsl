#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec2 x_26 = vec2(0.0f, 0.0f);
  bool x_39 = false;
  vec2 x_26_phi = vec2(0.0f, 0.0f);
  int x_5_phi = 0;
  bool x_40_phi = false;
  x_26_phi = vec2(0.0f, 0.0f);
  x_5_phi = 2;
  while (true) {
    vec2 x_27 = vec2(0.0f, 0.0f);
    int x_4 = 0;
    x_26 = x_26_phi;
    int x_5 = x_5_phi;
    if ((x_5 < 3)) {
    } else {
      break;
    }
    {
      vec2 x_32 = vec2(1.0f, float(x_5));
      x_27 = vec2(x_32.x, x_32.y);
      x_4 = (x_5 + 1);
      x_26_phi = x_27;
      x_5_phi = x_4;
    }
  }
  bool x_34 = (x_26.x != 1.0f);
  x_40_phi = x_34;
  if (!(x_34)) {
    x_39 = (x_26.y != 2.0f);
    x_40_phi = x_39;
  }
  if (x_40_phi) {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  } else {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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


