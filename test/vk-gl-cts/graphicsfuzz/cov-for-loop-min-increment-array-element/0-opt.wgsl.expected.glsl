#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
} x_6;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float arr[3] = float[3](0.0f, 0.0f, 0.0f);
  int i = 0;
  float x_36 = x_6.x_GLF_uniform_float_values[0].el;
  float x_38 = x_6.x_GLF_uniform_float_values[1].el;
  float x_40 = x_6.x_GLF_uniform_float_values[2].el;
  float tint_symbol_2[3] = float[3](x_36, x_38, x_40);
  arr = tint_symbol_2;
  i = 1;
  while (true) {
    int x_46 = i;
    int x_48 = x_9.x_GLF_uniform_int_values[2].el;
    if ((x_46 < min(x_48, 3))) {
    } else {
      break;
    }
    int x_53 = x_9.x_GLF_uniform_int_values[2].el;
    float x_55 = x_6.x_GLF_uniform_float_values[0].el;
    float x_57 = arr[x_53];
    arr[x_53] = (x_57 + x_55);
    {
      i = (i + 1);
    }
  }
  int x_63 = x_9.x_GLF_uniform_int_values[2].el;
  float x_65 = arr[x_63];
  float x_67 = x_6.x_GLF_uniform_float_values[3].el;
  if ((x_65 == x_67)) {
    int x_73 = x_9.x_GLF_uniform_int_values[1].el;
    int x_76 = x_9.x_GLF_uniform_int_values[0].el;
    int x_79 = x_9.x_GLF_uniform_int_values[0].el;
    int x_82 = x_9.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_73), float(x_76), float(x_79), float(x_82));
  } else {
    int x_86 = x_9.x_GLF_uniform_int_values[0].el;
    float x_87 = float(x_86);
    x_GLF_color = vec4(x_87, x_87, x_87, x_87);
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
  main_out tint_symbol_3 = main_out(x_GLF_color);
  return tint_symbol_3;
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


