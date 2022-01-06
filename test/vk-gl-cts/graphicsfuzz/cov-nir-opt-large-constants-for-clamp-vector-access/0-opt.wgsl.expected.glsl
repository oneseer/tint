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
  vec4 v1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int i = 0;
  int a = 0;
  vec4 indexable[2] = vec4[2](vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  vec4 indexable_1[2] = vec4[2](vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  float x_45 = x_6.x_GLF_uniform_float_values[0].el;
  v1 = vec4(x_45, x_45, x_45, x_45);
  int x_48 = x_9.x_GLF_uniform_int_values[1].el;
  i = x_48;
  while (true) {
    int x_53 = i;
    int x_55 = x_9.x_GLF_uniform_int_values[0].el;
    if ((x_53 < x_55)) {
    } else {
      break;
    }
    int x_58 = i;
    int x_60 = x_9.x_GLF_uniform_int_values[1].el;
    int x_62 = x_9.x_GLF_uniform_int_values[2].el;
    vec4 tint_symbol_2[2] = vec4[2](vec4(1.0f, 1.0f, 1.0f, 1.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
    indexable = tint_symbol_2;
    float x_65 = indexable[clamp(x_58, x_60, x_62)].x;
    a = int(x_65);
    float x_68 = x_6.x_GLF_uniform_float_values[0].el;
    float x_70 = x_6.x_GLF_uniform_float_values[1].el;
    float x_72 = x_6.x_GLF_uniform_float_values[1].el;
    float x_74 = x_6.x_GLF_uniform_float_values[0].el;
    float x_77 = x_6.x_GLF_uniform_float_values[1].el;
    float x_79 = x_6.x_GLF_uniform_float_values[0].el;
    float x_81 = x_6.x_GLF_uniform_float_values[0].el;
    float x_83 = x_6.x_GLF_uniform_float_values[1].el;
    int x_86 = a;
    vec4 tint_symbol_3[2] = vec4[2](vec4(x_68, x_70, x_72, x_74), vec4(x_77, x_79, x_81, x_83));
    indexable_1 = tint_symbol_3;
    vec4 x_88 = indexable_1[x_86];
    v1 = x_88;
    {
      i = (i + 1);
    }
  }
  x_GLF_color = v1;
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


