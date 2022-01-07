#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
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
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
} x_9;

void main_1() {
  int i = 0;
  int x_34 = x_6.x_GLF_uniform_int_values[2].el;
  float x_35 = float(x_34);
  x_GLF_color = vec4(x_35, x_35, x_35, x_35);
  float x_38 = tint_symbol.y;
  float x_40 = x_9.x_GLF_uniform_float_values[0].el;
  i = (1 << uint(((x_38 >= x_40) ? 2 : 1)));
  while (true) {
    bool x_57 = false;
    bool x_58_phi = false;
    int x_48 = i;
    int x_50 = x_6.x_GLF_uniform_int_values[0].el;
    bool x_51 = (x_48 != x_50);
    x_58_phi = x_51;
    if (x_51) {
      int x_54 = i;
      int x_56 = x_6.x_GLF_uniform_int_values[1].el;
      x_57 = (x_54 < x_56);
      x_58_phi = x_57;
    }
    if (x_58_phi) {
    } else {
      break;
    }
    int x_61 = x_6.x_GLF_uniform_int_values[0].el;
    int x_64 = x_6.x_GLF_uniform_int_values[2].el;
    int x_67 = x_6.x_GLF_uniform_int_values[2].el;
    int x_70 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_61), float(x_64), float(x_67), float(x_70));
    {
      i = (i + 1);
    }
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_4 {
  vec4 tint_symbol_2;
};
struct tint_symbol_5 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_1_inner(vec4 tint_symbol_2) {
  tint_symbol = tint_symbol_2;
  main_1();
  main_out tint_symbol_6 = main_out(x_GLF_color);
  return tint_symbol_6;
}

tint_symbol_5 tint_symbol_1(tint_symbol_4 tint_symbol_3) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_3.tint_symbol_2);
  tint_symbol_5 wrapper_result = tint_symbol_5(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_4 inputs;
  inputs.tint_symbol_2 = gl_FragCoord;
  tint_symbol_5 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


