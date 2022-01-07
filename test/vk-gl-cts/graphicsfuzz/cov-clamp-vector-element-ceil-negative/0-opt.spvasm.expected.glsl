#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_9;

void main_1() {
  vec2 v0 = vec2(0.0f, 0.0f);
  vec2 v1 = vec2(0.0f, 0.0f);
  float x_36 = x_6.x_GLF_uniform_float_values[1].el;
  v0 = vec2(x_36, -580.015014648f);
  vec2 x_38 = v0;
  float x_41 = x_6.x_GLF_uniform_float_values[0].el;
  float x_42 = -(x_41);
  v1 = clamp(ceil(x_38), vec2(x_42, x_42), vec2(100.0f, 100.0f));
  float x_46 = v1.y;
  float x_48 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_46 == -(x_48))) {
    int x_55 = x_9.x_GLF_uniform_int_values[0].el;
    int x_58 = x_9.x_GLF_uniform_int_values[1].el;
    int x_61 = x_9.x_GLF_uniform_int_values[1].el;
    int x_64 = x_9.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_55), float(x_58), float(x_61), float(x_64));
  } else {
    int x_68 = x_9.x_GLF_uniform_int_values[1].el;
    float x_69 = float(x_68);
    x_GLF_color = vec4(x_69, x_69, x_69, x_69);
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


