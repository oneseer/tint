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
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int i = 0;
  int x_27 = x_6.x_GLF_uniform_int_values[2].el;
  a = x_27;
  int x_29 = x_6.x_GLF_uniform_int_values[3].el;
  i = x_29;
  while (true) {
    int x_34 = i;
    int x_36 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_34 < x_36)) {
    } else {
      break;
    }
    int x_39 = i;
    int x_42 = x_6.x_GLF_uniform_int_values[2].el;
    if (((1 % x_39) == x_42)) {
      {
        i = (i + 1);
      }
      continue;
    }
    a = (a + 1);
    {
      i = (i + 1);
    }
  }
  int x_50 = a;
  int x_52 = x_6.x_GLF_uniform_int_values[1].el;
  if ((x_50 == x_52)) {
    int x_58 = x_6.x_GLF_uniform_int_values[3].el;
    int x_61 = x_6.x_GLF_uniform_int_values[2].el;
    int x_64 = x_6.x_GLF_uniform_int_values[2].el;
    int x_67 = x_6.x_GLF_uniform_int_values[3].el;
    x_GLF_color = vec4(float(x_58), float(x_61), float(x_64), float(x_67));
  } else {
    int x_71 = x_6.x_GLF_uniform_int_values[2].el;
    float x_72 = float(x_71);
    x_GLF_color = vec4(x_72, x_72, x_72, x_72);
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


