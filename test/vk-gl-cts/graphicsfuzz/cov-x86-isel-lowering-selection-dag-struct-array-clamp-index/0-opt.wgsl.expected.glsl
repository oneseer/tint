#version 310 es
precision mediump float;

struct S {
  int a;
  int b;
  int c;
};
struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  S A[2] = S[2](S(0, 0, 0), S(0, 0, 0));
  int x_29 = x_7.x_GLF_uniform_int_values[1].el;
  int x_31 = x_7.x_GLF_uniform_int_values[1].el;
  int x_33 = x_7.x_GLF_uniform_int_values[1].el;
  int x_35 = x_7.x_GLF_uniform_int_values[1].el;
  S tint_symbol_2 = S(x_31, x_33, x_35);
  A[x_29] = tint_symbol_2;
  int x_39 = x_7.x_GLF_uniform_int_values[0].el;
  int x_41 = x_7.x_GLF_uniform_int_values[1].el;
  int x_43 = x_7.x_GLF_uniform_int_values[1].el;
  int x_45 = x_7.x_GLF_uniform_int_values[1].el;
  S tint_symbol_3 = S(x_41, x_43, x_45);
  A[x_39] = tint_symbol_3;
  int x_49 = x_7.x_GLF_uniform_int_values[1].el;
  int x_51 = A[x_49].b;
  int x_53 = x_7.x_GLF_uniform_int_values[1].el;
  if ((x_51 == x_53)) {
    int x_58 = x_7.x_GLF_uniform_int_values[1].el;
    int x_61 = x_7.x_GLF_uniform_int_values[0].el;
    A[clamp(x_58, 1, 2)].b = x_61;
  }
  int x_64 = x_7.x_GLF_uniform_int_values[0].el;
  int x_66 = A[x_64].b;
  int x_68 = x_7.x_GLF_uniform_int_values[0].el;
  if ((x_66 == x_68)) {
    int x_74 = x_7.x_GLF_uniform_int_values[0].el;
    int x_77 = x_7.x_GLF_uniform_int_values[1].el;
    int x_80 = x_7.x_GLF_uniform_int_values[1].el;
    int x_83 = x_7.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_74), float(x_77), float(x_80), float(x_83));
  } else {
    int x_87 = x_7.x_GLF_uniform_int_values[0].el;
    float x_88 = float(x_87);
    x_GLF_color = vec4(x_88, x_88, x_88, x_88);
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
  main_out tint_symbol_4 = main_out(x_GLF_color);
  return tint_symbol_4;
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


