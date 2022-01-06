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
  int i = 0;
  int indexable[9] = int[9](0, 0, 0, 0, 0, 0, 0, 0, 0);
  int x_38 = x_6.x_GLF_uniform_int_values[2].el;
  a = x_38;
  int x_40 = x_6.x_GLF_uniform_int_values[3].el;
  i = x_40;
  while (true) {
    int x_45 = i;
    int x_47 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_45 < x_47)) {
    } else {
      break;
    }
    int x_50 = i;
    int x_52 = x_6.x_GLF_uniform_int_values[4].el;
    int tint_symbol_2[9] = int[9](1, 2, 3, 4, 5, 6, 7, 8, 9);
    indexable = tint_symbol_2;
    int x_55 = indexable[(x_50 % x_52)];
    a = (a + x_55);
    {
      i = (i + 1);
    }
  }
  int x_60 = a;
  int x_62 = x_6.x_GLF_uniform_int_values[1].el;
  if ((x_60 == x_62)) {
    int x_68 = x_6.x_GLF_uniform_int_values[2].el;
    int x_71 = x_6.x_GLF_uniform_int_values[3].el;
    int x_74 = x_6.x_GLF_uniform_int_values[3].el;
    int x_77 = x_6.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_68), float(x_71), float(x_74), float(x_77));
  } else {
    int x_81 = x_6.x_GLF_uniform_int_values[3].el;
    float x_82 = float(x_81);
    x_GLF_color = vec4(x_82, x_82, x_82, x_82);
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


