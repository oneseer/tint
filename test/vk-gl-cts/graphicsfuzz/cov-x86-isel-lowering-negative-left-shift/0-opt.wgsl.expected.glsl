#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
} x_6;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float A[2] = float[2](0.0f, 0.0f);
  int i = 0;
  int j = 0;
  bool x_101 = false;
  bool x_102_phi = false;
  float x_39 = x_6.x_GLF_uniform_float_values[1].el;
  A[0] = x_39;
  float x_42 = x_6.x_GLF_uniform_float_values[1].el;
  A[1] = x_42;
  int x_45 = x_9.x_GLF_uniform_int_values[0].el;
  i = x_45;
  while (true) {
    int x_50 = i;
    int x_52 = x_9.x_GLF_uniform_int_values[3].el;
    if ((x_50 < x_52)) {
    } else {
      break;
    }
    int x_56 = x_9.x_GLF_uniform_int_values[0].el;
    j = x_56;
    while (true) {
      int x_61 = j;
      int x_63 = x_9.x_GLF_uniform_int_values[2].el;
      if ((x_61 < x_63)) {
      } else {
        break;
      }
      switch(j) {
        case 1: {
          int x_78 = i;
          float x_80 = x_6.x_GLF_uniform_float_values[0].el;
          A[x_78] = x_80;
          break;
        }
        case 0: {
          if ((-2147483648 < i)) {
            {
              j = (j + 1);
            }
            continue;
          }
          int x_74 = i;
          float x_76 = x_6.x_GLF_uniform_float_values[2].el;
          A[x_74] = x_76;
          break;
        }
        default: {
          break;
        }
      }
      {
        j = (j + 1);
      }
    }
    {
      i = (i + 1);
    }
  }
  int x_87 = x_9.x_GLF_uniform_int_values[0].el;
  float x_89 = A[x_87];
  float x_91 = x_6.x_GLF_uniform_float_values[0].el;
  bool x_92 = (x_89 == x_91);
  x_102_phi = x_92;
  if (x_92) {
    int x_96 = x_9.x_GLF_uniform_int_values[1].el;
    float x_98 = A[x_96];
    float x_100 = x_6.x_GLF_uniform_float_values[0].el;
    x_101 = (x_98 == x_100);
    x_102_phi = x_101;
  }
  if (x_102_phi) {
    int x_107 = x_9.x_GLF_uniform_int_values[1].el;
    int x_110 = x_9.x_GLF_uniform_int_values[0].el;
    int x_113 = x_9.x_GLF_uniform_int_values[0].el;
    int x_116 = x_9.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_107), float(x_110), float(x_113), float(x_116));
  } else {
    int x_120 = x_9.x_GLF_uniform_int_values[1].el;
    float x_121 = float(x_120);
    x_GLF_color = vec4(x_121, x_121, x_121, x_121);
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


