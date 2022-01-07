#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  bool x_29 = false;
  float x_30 = 0.0f;
  float x_31 = 0.0f;
  float x_32 = 0.0f;
  bool x_33 = false;
  float x_34 = 0.0f;
  float x_35 = 0.0f;
  float x_36 = 0.0f;
  float f = 0.0f;
  float i = 0.0f;
  float param = 0.0f;
  float param_1 = 0.0f;
  f = 0.0f;
  i = 0.0f;
  while (true) {
    param = i;
    x_33 = false;
    while (true) {
      x_35 = param;
      while (true) {
        if ((x_35 == param)) {
          float x_53 = x_35;
          x_33 = true;
          x_34 = x_53;
          break;
        }
        x_35 = (x_35 + 1.0f);
        {
          if ((x_35 < param)) {
          } else {
            break;
          }
        }
      }
      if (x_33) {
        break;
      }
      x_33 = true;
      x_34 = 0.0f;
      break;
    }
    float x_61 = x_34;
    x_36 = x_61;
    f = x_61;
    param_1 = 1.0f;
    x_29 = false;
    while (true) {
      x_31 = param_1;
      while (true) {
        if ((x_31 == param_1)) {
          float x_75 = x_31;
          x_29 = true;
          x_30 = x_75;
          break;
        }
        x_31 = (x_31 + 1.0f);
        {
          if ((x_31 < param_1)) {
          } else {
            break;
          }
        }
      }
      if (x_29) {
        break;
      }
      x_29 = true;
      x_30 = 0.0f;
      break;
    }
    float x_83 = x_30;
    x_32 = x_83;
    float x_85 = (i + x_83);
    i = x_85;
    if ((x_85 < 6.0f)) {
    } else {
      break;
    }
  }
  if ((f == 5.0f)) {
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


