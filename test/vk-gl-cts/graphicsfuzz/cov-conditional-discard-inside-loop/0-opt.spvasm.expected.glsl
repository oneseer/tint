#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};
struct buf2 {
  vec2 injectionSwitch;
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
} x_6;
layout (binding = 2) uniform buf2_1 {
  vec2 injectionSwitch;
} x_9;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
} x_11;

void main_1() {
  int a = 0;
  int i = 0;
  a = 1;
  int x_38 = x_6.x_GLF_uniform_int_values[0].el;
  int x_41 = x_6.x_GLF_uniform_int_values[1].el;
  int x_44 = x_6.x_GLF_uniform_int_values[1].el;
  int x_47 = x_6.x_GLF_uniform_int_values[0].el;
  x_GLF_color = vec4(float(x_38), float(x_41), float(x_44), float(x_47));
  int x_51 = x_6.x_GLF_uniform_int_values[1].el;
  i = x_51;
  while (true) {
    int x_56 = i;
    int x_58 = x_6.x_GLF_uniform_int_values[2].el;
    if ((x_56 < x_58)) {
    } else {
      break;
    }
    int x_61 = a;
    a = (x_61 + 1);
    if ((x_61 > 3)) {
      break;
    }
    float x_67 = x_9.injectionSwitch.x;
    float x_69 = x_11.x_GLF_uniform_float_values[0].el;
    if ((x_67 > x_69)) {
      discard;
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


