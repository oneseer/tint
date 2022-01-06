#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[2];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_5;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[2];
} x_8;

void main_1() {
  int i = 0;
  int x_29 = x_5.x_GLF_uniform_int_values[0].el;
  float x_30 = float(x_29);
  x_GLF_color = vec4(x_30, x_30, x_30, x_30);
  int x_33 = x_5.x_GLF_uniform_int_values[0].el;
  i = x_33;
  while (true) {
    int x_38 = i;
    int x_40 = x_5.x_GLF_uniform_int_values[1].el;
    if ((x_38 < x_40)) {
    } else {
      break;
    }
    float x_44 = x_8.x_GLF_uniform_float_values[1].el;
    if (!((x_44 <= float(i)))) {
      float x_52 = x_8.x_GLF_uniform_float_values[0].el;
      int x_53 = i;
      int x_55 = i;
      float x_58 = x_8.x_GLF_uniform_float_values[0].el;
      x_GLF_color = (x_GLF_color + vec4(x_52, float(x_53), float(x_55), x_58));
    }
    {
      i = (i + 1);
    }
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


