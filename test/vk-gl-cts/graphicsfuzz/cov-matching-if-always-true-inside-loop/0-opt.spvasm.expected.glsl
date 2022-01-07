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
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int func_i1_(inout int x) {
  int a = 0;
  int i = 0;
  int indexable[4] = int[4](0, 0, 0, 0);
  int x_72 = x_8.x_GLF_uniform_int_values[0].el;
  a = x_72;
  int x_74 = x_8.x_GLF_uniform_int_values[0].el;
  i = x_74;
  while (true) {
    int x_79 = i;
    int x_81 = x_8.x_GLF_uniform_int_values[1].el;
    if ((x_79 < x_81)) {
    } else {
      break;
    }
    int x_85 = x_8.x_GLF_uniform_int_values[3].el;
    int x_87 = x_8.x_GLF_uniform_int_values[3].el;
    int x_89 = x_8.x_GLF_uniform_int_values[3].el;
    int x_91 = x_8.x_GLF_uniform_int_values[3].el;
    int x_93 = a;
    int tint_symbol_2[4] = int[4](x_85, x_87, x_89, x_91);
    indexable = tint_symbol_2;
    int x_95 = indexable[x_93];
    int x_96 = x;
    if ((x_95 > x_96)) {
      if (true) {
        int x_105 = x_8.x_GLF_uniform_int_values[3].el;
        return x_105;
      } else {
        int x_107 = x_8.x_GLF_uniform_int_values[3].el;
        a = x_107;
      }
    } else {
      if (true) {
        int x_111 = x_8.x_GLF_uniform_int_values[4].el;
        return x_111;
      }
    }
    {
      i = (i + 1);
    }
  }
  int x_115 = x_8.x_GLF_uniform_int_values[0].el;
  return x_115;
}

void main_1() {
  int a_1 = 0;
  int param = 0;
  int param_1 = 0;
  int x_39 = x_8.x_GLF_uniform_int_values[0].el;
  param = x_39;
  int x_40 = func_i1_(param);
  a_1 = x_40;
  int x_42 = x_8.x_GLF_uniform_int_values[3].el;
  param_1 = x_42;
  int x_43 = func_i1_(param_1);
  a_1 = (a_1 + x_43);
  int x_46 = a_1;
  int x_48 = x_8.x_GLF_uniform_int_values[2].el;
  if ((x_46 == x_48)) {
    int x_54 = x_8.x_GLF_uniform_int_values[3].el;
    int x_57 = x_8.x_GLF_uniform_int_values[0].el;
    int x_60 = x_8.x_GLF_uniform_int_values[0].el;
    int x_63 = x_8.x_GLF_uniform_int_values[3].el;
    x_GLF_color = vec4(float(x_54), float(x_57), float(x_60), float(x_63));
  } else {
    int x_67 = x_8.x_GLF_uniform_int_values[0].el;
    float x_68 = float(x_67);
    x_GLF_color = vec4(x_68, x_68, x_68, x_68);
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


