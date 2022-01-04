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
  int a = 0;
  int x_28 = x_6.x_GLF_uniform_int_values[1].el;
  a = x_28;
  int x_29 = a;
  int x_31 = x_6.x_GLF_uniform_int_values[2].el;
  int x_37 = x_6.x_GLF_uniform_int_values[0].el;
  if (((ivec2(x_29, x_29) / ivec2(x_31, 63677)).y == x_37)) {
    int x_43 = x_6.x_GLF_uniform_int_values[2].el;
    int x_46 = x_6.x_GLF_uniform_int_values[0].el;
    int x_49 = x_6.x_GLF_uniform_int_values[0].el;
    int x_52 = x_6.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_43), float(x_46), float(x_49), float(x_52));
  } else {
    int x_56 = x_6.x_GLF_uniform_int_values[0].el;
    float x_57 = float(x_56);
    x_GLF_color = vec4(x_57, x_57, x_57, x_57);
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


