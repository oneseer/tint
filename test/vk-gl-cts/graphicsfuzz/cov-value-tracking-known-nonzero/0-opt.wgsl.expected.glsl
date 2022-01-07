#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int sum = 0;
  int i = 0;
  a = 65536;
  int x_29 = x_7.x_GLF_uniform_int_values[0].el;
  sum = x_29;
  int x_31 = x_7.x_GLF_uniform_int_values[1].el;
  if ((1 == x_31)) {
    a = (a - 1);
  }
  i = 0;
  while (true) {
    if ((i < a)) {
    } else {
      break;
    }
    sum = (sum + i);
    {
      int x_49 = x_7.x_GLF_uniform_int_values[2].el;
      i = (i + x_49);
    }
  }
  int x_52 = sum;
  int x_54 = x_7.x_GLF_uniform_int_values[3].el;
  if ((x_52 == x_54)) {
    int x_60 = x_7.x_GLF_uniform_int_values[1].el;
    int x_63 = x_7.x_GLF_uniform_int_values[0].el;
    int x_66 = x_7.x_GLF_uniform_int_values[0].el;
    int x_69 = x_7.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_60), float(x_63), float(x_66), float(x_69));
  } else {
    int x_73 = x_7.x_GLF_uniform_int_values[0].el;
    float x_74 = float(x_73);
    x_GLF_color = vec4(x_74, x_74, x_74, x_74);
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


