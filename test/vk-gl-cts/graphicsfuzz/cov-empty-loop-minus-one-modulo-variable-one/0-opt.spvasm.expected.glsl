#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int arr[10] = int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  int a = 0;
  int i = 0;
  int tint_symbol_2[10] = int[10](1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
  arr = tint_symbol_2;
  a = 0;
  int x_42 = x_7.x_GLF_uniform_int_values[1].el;
  int x_44 = arr[x_42];
  if ((x_44 == 2)) {
    int x_49 = x_7.x_GLF_uniform_int_values[2].el;
    i = x_49;
    while (true) {
      int x_54 = i;
      int x_56 = x_7.x_GLF_uniform_int_values[0].el;
      if ((x_54 < x_56)) {
      } else {
        break;
      }
      {
        i = (i + 1);
      }
    }
    a = (a + 1);
  }
  int x_63 = a;
  int x_66 = x_7.x_GLF_uniform_int_values[2].el;
  if (((-1 % x_63) == x_66)) {
    int x_71 = x_7.x_GLF_uniform_int_values[1].el;
    int x_75 = x_7.x_GLF_uniform_int_values[2].el;
    arr[ivec2(x_71, x_71).y] = x_75;
  }
  int x_78 = x_7.x_GLF_uniform_int_values[1].el;
  int x_80 = arr[x_78];
  int x_82 = x_7.x_GLF_uniform_int_values[2].el;
  if ((x_80 == x_82)) {
    int x_88 = x_7.x_GLF_uniform_int_values[1].el;
    int x_91 = x_7.x_GLF_uniform_int_values[2].el;
    int x_94 = x_7.x_GLF_uniform_int_values[2].el;
    int x_97 = x_7.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_88), float(x_91), float(x_94), float(x_97));
  } else {
    int x_101 = x_7.x_GLF_uniform_int_values[2].el;
    float x_102 = float(x_101);
    x_GLF_color = vec4(x_102, x_102, x_102, x_102);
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


