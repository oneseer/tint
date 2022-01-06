#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_5;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_8;

void main_1() {
  float a = 0.0f;
  float x_31 = x_5.x_GLF_uniform_float_values[1].el;
  x_GLF_color = vec4(x_31, x_31, x_31, x_31);
  float x_34 = x_5.x_GLF_uniform_float_values[0].el;
  a = x_34;
  while (true) {
    float x_40 = x_5.x_GLF_uniform_float_values[0].el;
    float x_43 = x_5.x_GLF_uniform_float_values[0].el;
    if (((x_40 / 0.200000003f) < x_43)) {
      return;
    }
    float x_48 = x_5.x_GLF_uniform_float_values[0].el;
    float x_51 = x_5.x_GLF_uniform_float_values[0].el;
    if (((x_48 / 0.200000003f) < x_51)) {
      return;
    }
    float x_56 = x_5.x_GLF_uniform_float_values[0].el;
    float x_59 = x_5.x_GLF_uniform_float_values[0].el;
    if (((x_56 / 0.200000003f) < x_59)) {
      return;
    }
    float x_64 = x_5.x_GLF_uniform_float_values[0].el;
    float x_67 = x_5.x_GLF_uniform_float_values[0].el;
    if (((x_64 / 0.200000003f) < x_67)) {
      return;
    } else {
      a = 0.0f;
    }
    {
      if (!((a == 0.0f))) {
      } else {
        break;
      }
    }
  }
  int x_75 = x_8.x_GLF_uniform_int_values[1].el;
  int x_78 = x_8.x_GLF_uniform_int_values[0].el;
  int x_81 = x_8.x_GLF_uniform_int_values[0].el;
  int x_84 = x_8.x_GLF_uniform_int_values[1].el;
  x_GLF_color = vec4(float(x_75), float(x_78), float(x_81), float(x_84));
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


