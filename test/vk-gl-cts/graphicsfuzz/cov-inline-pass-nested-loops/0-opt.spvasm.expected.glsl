#version 310 es
precision mediump float;

struct buf0 {
  int zero;
};

layout (binding = 0) uniform buf0_1 {
  int zero;
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

vec4 returnRed_() {
  bool x_33 = false;
  vec4 x_34 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 x_48 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  bool x_36_phi = false;
  vec4 x_51_phi = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  x_36_phi = false;
  while (true) {
    vec4 x_48_phi = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    bool x_49_phi = false;
    bool x_36 = x_36_phi;
    while (true) {
      int x_44 = x_6.zero;
      if ((x_44 == 1)) {
        x_33 = true;
        x_34 = vec4(1.0f, 0.0f, 0.0f, 1.0f);
        x_48_phi = vec4(1.0f, 0.0f, 0.0f, 1.0f);
        x_49_phi = true;
        break;
      }
      {
        x_48_phi = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        x_49_phi = false;
        if (false) {
        } else {
          break;
        }
      }
    }
    x_48 = x_48_phi;
    bool x_49 = x_49_phi;
    x_51_phi = x_48;
    if (x_49) {
      break;
    }
    x_33 = true;
    x_34 = vec4(1.0f, 0.0f, 0.0f, 1.0f);
    x_51_phi = vec4(1.0f, 0.0f, 0.0f, 1.0f);
    break;
    {
      x_36_phi = false;
    }
  }
  return x_51_phi;
}

void main_1() {
  while (true) {
    vec4 x_30 = returnRed_();
    x_GLF_color = x_30;
    if (false) {
    } else {
      break;
    }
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


