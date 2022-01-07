#version 310 es
precision mediump float;

struct buf0 {
  float three;
};

layout (binding = 0) uniform buf0_1 {
  float three;
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

float func_() {
  float b = 0.0f;
  float x_34 = 0.0f;
  float x_34_phi = 0.0f;
  float x_48_phi = 0.0f;
  b = 2.0f;
  x_34_phi = 2.0f;
  while (true) {
    x_34 = x_34_phi;
    float x_39 = x_7.three;
    if ((x_39 == 0.0f)) {
      x_48_phi = x_34;
      break;
    }
    float x_44 = x_7.three;
    if ((x_44 == 0.0f)) {
      return 1.0f;
    }
    b = 1.0f;
    {
      x_34_phi = 1.0f;
      x_48_phi = 1.0f;
      if (false) {
      } else {
        break;
      }
    }
  }
  return x_48_phi;
}

void main_1() {
  float x_27 = func_();
  if ((x_27 == 1.0f)) {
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


