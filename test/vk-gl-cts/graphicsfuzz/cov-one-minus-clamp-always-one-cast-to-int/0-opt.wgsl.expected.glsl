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
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f = 0.0f;
  int a = 0;
  f = 2.0f;
  a = int((1.0f - clamp(1.0f, 1.0f, f)));
  int x_31 = a;
  int x_33 = x_7.x_GLF_uniform_int_values[1].el;
  if ((x_31 == x_33)) {
    int x_39 = x_7.x_GLF_uniform_int_values[0].el;
    int x_42 = x_7.x_GLF_uniform_int_values[1].el;
    int x_45 = x_7.x_GLF_uniform_int_values[1].el;
    int x_48 = x_7.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_39), float(x_42), float(x_45), float(x_48));
  } else {
    int x_52 = x_7.x_GLF_uniform_int_values[1].el;
    float x_53 = float(x_52);
    x_GLF_color = vec4(x_53, x_53, x_53, x_53);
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


