#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[2];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_6;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[2];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 v = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  float f = 0.0f;
  bool x_56 = false;
  bool x_57_phi = false;
  int x_32 = x_6.x_GLF_uniform_int_values[0].el;
  int x_35 = x_6.x_GLF_uniform_int_values[0].el;
  int x_38 = x_6.x_GLF_uniform_int_values[0].el;
  v = vec4(float(x_32), float(x_35), -621.596008301f, float(x_38));
  f = atan(trunc(v)).z;
  float x_45 = f;
  float x_47 = x_9.x_GLF_uniform_float_values[0].el;
  bool x_49 = (x_45 > -(x_47));
  x_57_phi = x_49;
  if (x_49) {
    float x_52 = f;
    float x_54 = x_9.x_GLF_uniform_float_values[1].el;
    x_56 = (x_52 < -(x_54));
    x_57_phi = x_56;
  }
  if (x_57_phi) {
    int x_62 = x_6.x_GLF_uniform_int_values[1].el;
    int x_65 = x_6.x_GLF_uniform_int_values[0].el;
    int x_68 = x_6.x_GLF_uniform_int_values[0].el;
    int x_71 = x_6.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_62), float(x_65), float(x_68), float(x_71));
  } else {
    int x_75 = x_6.x_GLF_uniform_int_values[0].el;
    float x_76 = float(x_75);
    x_GLF_color = vec4(x_76, x_76, x_76, x_76);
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


