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
  int x_25 = x_6.x_GLF_uniform_int_values[2].el;
  a = x_25;
  while (true) {
    if ((a >= 0)) {
    } else {
      break;
    }
    a = ((a / 2) - 1);
  }
  int x_36 = a;
  int x_38 = x_6.x_GLF_uniform_int_values[0].el;
  if ((x_36 == -(x_38))) {
    int x_45 = x_6.x_GLF_uniform_int_values[0].el;
    int x_48 = x_6.x_GLF_uniform_int_values[1].el;
    int x_51 = x_6.x_GLF_uniform_int_values[1].el;
    int x_54 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_45), float(x_48), float(x_51), float(x_54));
  } else {
    int x_58 = x_6.x_GLF_uniform_int_values[1].el;
    float x_59 = float(x_58);
    x_GLF_color = vec4(x_59, x_59, x_59, x_59);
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


