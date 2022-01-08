#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_7;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
} x_11;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int i = 0;
  int j = 0;
  int k = 0;
  color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
  int x_37 = x_7.x_GLF_uniform_int_values[0].el;
  i = x_37;
  while (true) {
    int x_42 = i;
    int x_44 = x_7.x_GLF_uniform_int_values[1].el;
    if ((x_42 < x_44)) {
    } else {
      break;
    }
    switch(i) {
      case 2: {
        int x_83 = i;
        float x_85 = x_11.x_GLF_uniform_float_values[0].el;
        color[x_83] = x_85;
        break;
      }
      case 1: {
        int x_52 = x_7.x_GLF_uniform_int_values[0].el;
        j = x_52;
        {
          for(; (i > i); j = (j + 1)) {
            int x_62 = x_7.x_GLF_uniform_int_values[0].el;
            k = x_62;
            {
              for(; (k < i); k = (k + 1)) {
                int x_71 = k;
                float x_73 = x_11.x_GLF_uniform_float_values[0].el;
                color[x_71] = x_73;
              }
            }
          }
        }
        int x_79 = i;
        float x_81 = x_11.x_GLF_uniform_float_values[0].el;
        color[x_79] = x_81;
        break;
      }
      default: {
        break;
      }
    }
    {
      i = (i + 1);
    }
  }
  x_GLF_color = color;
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


