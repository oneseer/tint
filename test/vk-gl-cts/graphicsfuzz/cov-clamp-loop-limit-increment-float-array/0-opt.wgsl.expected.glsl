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
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_6;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float sums[3] = float[3](0.0f, 0.0f, 0.0f);
  int i = 0;
  mat2x4 indexable = mat2x4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  float x_40 = x_6.x_GLF_uniform_float_values[0].el;
  float x_42 = x_6.x_GLF_uniform_float_values[0].el;
  float x_44 = x_6.x_GLF_uniform_float_values[0].el;
  float tint_symbol_2[3] = float[3](x_40, x_42, x_44);
  sums = tint_symbol_2;
  i = 0;
  while (true) {
    int x_50 = i;
    int x_52 = x_9.x_GLF_uniform_int_values[0].el;
    int x_54 = x_9.x_GLF_uniform_int_values[0].el;
    if ((x_50 < clamp(x_52, x_54, 2))) {
    } else {
      break;
    }
    int x_59 = x_9.x_GLF_uniform_int_values[2].el;
    float x_61 = x_6.x_GLF_uniform_float_values[0].el;
    int x_65 = i;
    int x_67 = x_9.x_GLF_uniform_int_values[1].el;
    indexable = mat2x4(vec4(x_61, 0.0f, 0.0f, 0.0f), vec4(0.0f, x_61, 0.0f, 0.0f));
    float x_69 = indexable[x_65][x_67];
    float x_71 = sums[x_59];
    sums[x_59] = (x_71 + x_69);
    {
      i = (i + 1);
    }
  }
  int x_77 = x_9.x_GLF_uniform_int_values[2].el;
  float x_79 = sums[x_77];
  float x_81 = x_6.x_GLF_uniform_float_values[1].el;
  if ((x_79 == x_81)) {
    int x_87 = x_9.x_GLF_uniform_int_values[0].el;
    int x_90 = x_9.x_GLF_uniform_int_values[1].el;
    int x_93 = x_9.x_GLF_uniform_int_values[1].el;
    int x_96 = x_9.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_87), float(x_90), float(x_93), float(x_96));
  } else {
    int x_100 = x_9.x_GLF_uniform_int_values[1].el;
    float x_101 = float(x_100);
    x_GLF_color = vec4(x_101, x_101, x_101, x_101);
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


