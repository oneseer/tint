vk-gl-cts/graphicsfuzz/unreachable-loops-in-switch/0.wgsl:33:11 warning: code is unreachable
          fallthrough;
          ^^^^^^^^^^^

#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int i = 0;
  float data[1] = float[1](0.0f);
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  i = 0;
  {
    for(; (i < 1); i = (i + 1)) {
      float x_40 = data[i];
      float x_42 = data[0];
      if ((x_40 < x_42)) {
        if (false) {
          if ((float(i) >= 1.0f)) {
          }
        }
        switch(0) {
          case 1: {
            while (true) {
              if (true) {
              } else {
                break;
              }
            }
            while (true) {
            }
            /* fallthrough */
          }
          case 0: {
            data[0] = 2.0f;
            break;
          }
          default: {
            break;
          }
        }
      }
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


