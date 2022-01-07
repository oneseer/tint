#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};

int x_GLF_global_loop_count = 0;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  x_GLF_global_loop_count = 0;
  int x_27 = x_6.x_GLF_uniform_int_values[0].el;
  switch(x_27) {
    case 0: {
      if (true) {
        int x_34 = x_6.x_GLF_uniform_int_values[1].el;
        float x_35 = float(x_34);
        x_GLF_color = vec4(x_35, x_35, x_35, x_35);
        return;
      }
      /* fallthrough */
    }
    case 1: {
      if (true) {
        int x_40 = x_6.x_GLF_uniform_int_values[0].el;
        int x_43 = x_6.x_GLF_uniform_int_values[1].el;
        int x_46 = x_6.x_GLF_uniform_int_values[1].el;
        int x_49 = x_6.x_GLF_uniform_int_values[0].el;
        x_GLF_color = vec4(float(x_40), float(x_43), float(x_46), float(x_49));
        if (false) {
          int x_55 = x_6.x_GLF_uniform_int_values[0].el;
          float x_56 = float(x_55);
          x_GLF_color = vec4(x_56, x_56, x_56, x_56);
          while (true) {
            x_GLF_global_loop_count = (x_GLF_global_loop_count + 1);
            if (false) {
              return;
            }
            if (true) {
              return;
            }
            {
              if ((x_GLF_global_loop_count < 100)) {
              } else {
                break;
              }
            }
          }
        }
      }
      break;
    }
    default: {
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


