#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int i = 0;
  float x_51 = x_6.injectionSwitch.x;
  i = int(x_51);
  switch(i) {
    case 0: {
      while (true) {
        i = (i + 1);
        switch(i) {
          case 2: {
            i = (i + 5);
            break;
          }
          case 1: {
            {
              if ((i > 200)) {
              } else {
                break;
              }
            }
            continue;
            break;
          }
          default: {
            i = (i + 7);
            break;
          }
        }
        {
          if ((i > 200)) {
          } else {
            break;
          }
        }
      }
      if ((i > 100)) {
        i = (i - 2);
        break;
      }
      /* fallthrough */
    }
    default: {
      i = (i - 3);
      break;
    }
  }
  if ((i == -2)) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 1.0f);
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


