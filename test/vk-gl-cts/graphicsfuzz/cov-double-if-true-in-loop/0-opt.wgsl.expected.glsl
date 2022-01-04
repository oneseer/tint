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

int func_() {
  int i = 0;
  int x_53 = x_7.x_GLF_uniform_int_values[0].el;
  i = x_53;
  while (true) {
    i = (i + 1);
    if (true) {
      if (true) {
        int x_65 = x_7.x_GLF_uniform_int_values[2].el;
        return x_65;
      }
    }
    {
      int x_66 = i;
      int x_68 = x_7.x_GLF_uniform_int_values[1].el;
      if ((x_66 < x_68)) {
      } else {
        break;
      }
    }
  }
  int x_71 = x_7.x_GLF_uniform_int_values[0].el;
  return x_71;
}

void main_1() {
  int x_27 = func_();
  int x_29 = x_7.x_GLF_uniform_int_values[2].el;
  if ((x_27 == x_29)) {
    int x_35 = x_7.x_GLF_uniform_int_values[2].el;
    int x_38 = x_7.x_GLF_uniform_int_values[0].el;
    int x_41 = x_7.x_GLF_uniform_int_values[0].el;
    int x_44 = x_7.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_35), float(x_38), float(x_41), float(x_44));
  } else {
    int x_48 = x_7.x_GLF_uniform_int_values[0].el;
    float x_49 = float(x_48);
    x_GLF_color = vec4(x_49, x_49, x_49, x_49);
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


