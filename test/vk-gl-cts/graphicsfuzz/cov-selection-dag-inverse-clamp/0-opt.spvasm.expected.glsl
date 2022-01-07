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
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int c = 0;
  int i = 0;
  int x_27 = x_6.x_GLF_uniform_int_values[2].el;
  c = x_27;
  int x_29 = x_6.x_GLF_uniform_int_values[2].el;
  i = x_29;
  while (true) {
    int x_34 = i;
    int x_36 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_34 < x_36)) {
    } else {
      break;
    }
    c = ~(i);
    c = clamp(c, 0, 3);
    {
      i = (i + 1);
    }
  }
  int x_46 = x_6.x_GLF_uniform_int_values[1].el;
  float x_47 = float(x_46);
  x_GLF_color = vec4(x_47, x_47, x_47, x_47);
  int x_49 = c;
  int x_51 = x_6.x_GLF_uniform_int_values[1].el;
  if ((x_49 == x_51)) {
    int x_56 = x_6.x_GLF_uniform_int_values[2].el;
    int x_59 = x_6.x_GLF_uniform_int_values[1].el;
    int x_62 = x_6.x_GLF_uniform_int_values[1].el;
    int x_65 = x_6.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_56), float(x_59), float(x_62), float(x_65));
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


