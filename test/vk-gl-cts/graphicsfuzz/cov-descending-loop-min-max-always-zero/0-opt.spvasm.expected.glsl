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
  float f = 0.0f;
  int i = 0;
  float a = 0.0f;
  float x_37 = x_6.x_GLF_uniform_float_values[1].el;
  f = x_37;
  int x_39 = x_9.x_GLF_uniform_int_values[1].el;
  i = x_39;
  while (true) {
    int x_44 = i;
    int x_46 = x_9.x_GLF_uniform_int_values[0].el;
    if ((x_44 > x_46)) {
    } else {
      break;
    }
    a = (1.0f - max(1.0f, float(i)));
    f = min(max(a, 0.0f), 0.0f);
    {
      i = (i - 1);
    }
  }
  float x_58 = f;
  float x_60 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_58 == x_60)) {
    int x_66 = x_9.x_GLF_uniform_int_values[2].el;
    float x_68 = f;
    int x_70 = x_9.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_66), x_68, float(x_70), 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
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


