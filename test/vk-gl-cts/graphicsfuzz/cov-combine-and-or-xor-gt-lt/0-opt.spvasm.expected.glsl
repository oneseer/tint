#version 310 es
precision mediump float;

struct buf1 {
  vec2 v1;
};
struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};

layout (binding = 1) uniform buf1_1 {
  vec2 v1;
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_8;

void main_1() {
  bool b = false;
  b = true;
  float x_38 = x_6.v1.x;
  float x_40 = x_6.v1.y;
  if ((x_38 > x_40)) {
    float x_45 = x_6.v1.x;
    float x_47 = x_6.v1.y;
    if ((x_45 < x_47)) {
      b = false;
    }
  }
  if (b) {
    int x_10 = x_8.x_GLF_uniform_int_values[0].el;
    int x_11 = x_8.x_GLF_uniform_int_values[1].el;
    int x_12 = x_8.x_GLF_uniform_int_values[1].el;
    int x_13 = x_8.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_10), float(x_11), float(x_12), float(x_13));
  } else {
    int x_14 = x_8.x_GLF_uniform_int_values[1].el;
    float x_65 = float(x_14);
    x_GLF_color = vec4(x_65, x_65, x_65, x_65);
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


