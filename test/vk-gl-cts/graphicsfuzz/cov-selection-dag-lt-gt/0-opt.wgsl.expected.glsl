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
} x_5;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_7;

void main_1() {
  float x_29 = x_5.v1.x;
  float x_31 = x_5.v1.y;
  if ((x_29 < x_31)) {
    int x_37 = x_7.x_GLF_uniform_int_values[0].el;
    int x_40 = x_7.x_GLF_uniform_int_values[1].el;
    int x_43 = x_7.x_GLF_uniform_int_values[1].el;
    int x_46 = x_7.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_37), float(x_40), float(x_43), float(x_46));
    float x_50 = x_5.v1.x;
    float x_52 = x_5.v1.y;
    if ((x_50 > x_52)) {
      int x_57 = x_7.x_GLF_uniform_int_values[0].el;
      float x_58 = float(x_57);
      x_GLF_color = vec4(x_58, x_58, x_58, x_58);
    }
    return;
  } else {
    int x_61 = x_7.x_GLF_uniform_int_values[1].el;
    float x_62 = float(x_61);
    x_GLF_color = vec4(x_62, x_62, x_62, x_62);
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


