#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct buf2 {
  float zero;
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_5;
layout (binding = 2) uniform buf2_1 {
  float zero;
} x_7;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_10;

void main_1() {
  int i = 0;
  float x_38 = x_5.x_GLF_uniform_float_values[0].el;
  x_GLF_color = vec4(x_38, x_38, x_38, x_38);
  float x_41 = x_7.zero;
  float x_43 = x_5.x_GLF_uniform_float_values[0].el;
  if ((x_41 > x_43)) {
    while (true) {
      float x_53 = x_5.x_GLF_uniform_float_values[1].el;
      x_GLF_color = vec4(x_53, x_53, x_53, x_53);
      {
        if (true) {
        } else {
          break;
        }
      }
    }
  } else {
    while (true) {
      while (true) {
        if (true) {
        } else {
          break;
        }
        int x_13 = x_10.x_GLF_uniform_int_values[1].el;
        i = x_13;
        while (true) {
          int x_14 = i;
          int x_15 = x_10.x_GLF_uniform_int_values[0].el;
          if ((x_14 < x_15)) {
          } else {
            break;
          }
          float x_73 = x_5.x_GLF_uniform_float_values[1].el;
          float x_75 = x_5.x_GLF_uniform_float_values[0].el;
          float x_77 = x_5.x_GLF_uniform_float_values[0].el;
          float x_79 = x_5.x_GLF_uniform_float_values[1].el;
          x_GLF_color = vec4(x_73, x_75, x_77, x_79);
          {
            i = (i + 1);
          }
        }
        break;
      }
      {
        float x_82 = x_7.zero;
        float x_84 = x_5.x_GLF_uniform_float_values[0].el;
        if ((x_82 > x_84)) {
        } else {
          break;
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


