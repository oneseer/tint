#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[5];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[5];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float a = 0.0f;
  float b = 0.0f;
  bool x_51 = false;
  bool x_52_phi = false;
  float x_28 = x_6.x_GLF_uniform_float_values[2].el;
  float x_30 = x_6.x_GLF_uniform_float_values[3].el;
  float x_32 = x_6.x_GLF_uniform_float_values[3].el;
  float x_34 = x_6.x_GLF_uniform_float_values[2].el;
  a = ((x_32 > x_34) ? x_30 : x_28);
  b = cos(log(a));
  float x_40 = b;
  x_GLF_color = vec4(x_40, x_40, x_40, x_40);
  float x_42 = b;
  float x_44 = x_6.x_GLF_uniform_float_values[0].el;
  bool x_45 = (x_42 > x_44);
  x_52_phi = x_45;
  if (x_45) {
    float x_48 = b;
    float x_50 = x_6.x_GLF_uniform_float_values[1].el;
    x_51 = (x_48 < x_50);
    x_52_phi = x_51;
  }
  if (x_52_phi) {
    float x_56 = x_6.x_GLF_uniform_float_values[3].el;
    float x_58 = x_6.x_GLF_uniform_float_values[4].el;
    float x_60 = x_6.x_GLF_uniform_float_values[4].el;
    float x_62 = x_6.x_GLF_uniform_float_values[3].el;
    x_GLF_color = vec4(x_56, x_58, x_60, x_62);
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


