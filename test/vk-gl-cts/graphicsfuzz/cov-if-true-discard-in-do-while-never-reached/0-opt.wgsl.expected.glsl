#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  a = 1;
  while (true) {
    int x_29 = a;
    int x_31 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_29 >= x_31)) {
      break;
    }
    if (true) {
      discard;
    }
    a = (a + 1);
    {
      if ((a != 1)) {
      } else {
        break;
      }
    }
  }
  if ((a == 1)) {
    int x_47 = x_6.x_GLF_uniform_int_values[0].el;
    int x_50 = x_6.x_GLF_uniform_int_values[0].el;
    int x_53 = x_6.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(1.0f, float(x_47), float(x_50), float(x_53));
  } else {
    int x_57 = x_6.x_GLF_uniform_int_values[0].el;
    float x_58 = float(x_57);
    x_GLF_color = vec4(x_58, x_58, x_58, x_58);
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


