#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[5];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[5];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int b = 0;
  int i = 0;
  int i_1 = 0;
  int i_2 = 0;
  int indexable[2] = int[2](0, 0);
  int x_36 = x_6.x_GLF_uniform_int_values[2].el;
  a = x_36;
  int x_38 = x_6.x_GLF_uniform_int_values[3].el;
  b = x_38;
  int x_40 = x_6.x_GLF_uniform_int_values[2].el;
  float x_41 = float(x_40);
  x_GLF_color = vec4(x_41, x_41, x_41, x_41);
  int x_44 = x_6.x_GLF_uniform_int_values[2].el;
  i = x_44;
  while (true) {
    int x_49 = i;
    int x_51 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_49 < x_51)) {
    } else {
      break;
    }
    int x_54 = i;
    int x_56 = x_6.x_GLF_uniform_int_values[3].el;
    if ((x_54 > x_56)) {
      a = (a + 1);
      if (false) {
        int x_65 = x_6.x_GLF_uniform_int_values[2].el;
        i_1 = x_65;
        while (true) {
          int x_70 = i_1;
          int x_72 = x_6.x_GLF_uniform_int_values[0].el;
          if ((x_70 < x_72)) {
          } else {
            break;
          }
          return;
        }
      }
    }
    {
      i = (i + 1);
    }
  }
  int x_78 = x_6.x_GLF_uniform_int_values[2].el;
  i_2 = x_78;
  while (true) {
    int x_83 = i_2;
    int x_85 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_83 < x_85)) {
    } else {
      break;
    }
    int x_89 = x_6.x_GLF_uniform_int_values[3].el;
    int x_91 = x_6.x_GLF_uniform_int_values[4].el;
    int x_93 = b;
    int tint_symbol_2[2] = int[2](x_89, x_91);
    indexable = tint_symbol_2;
    int x_95 = indexable[x_93];
    a = (a + x_95);
    {
      i_2 = (i_2 + 1);
    }
  }
  int x_100 = a;
  int x_102 = x_6.x_GLF_uniform_int_values[1].el;
  if ((x_100 == x_102)) {
    int x_107 = x_6.x_GLF_uniform_int_values[3].el;
    int x_110 = x_6.x_GLF_uniform_int_values[2].el;
    int x_113 = x_6.x_GLF_uniform_int_values[2].el;
    int x_116 = x_6.x_GLF_uniform_int_values[3].el;
    x_GLF_color = vec4(float(x_107), float(x_110), float(x_113), float(x_116));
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
  main_out tint_symbol_3 = main_out(x_GLF_color);
  return tint_symbol_3;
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


