#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  mat2 m0 = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  mat2 m1 = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  vec2 v = vec2(0.0f, 0.0f);
  float x_35 = x_6.x_GLF_uniform_float_values[0].el;
  float x_37 = x_6.x_GLF_uniform_float_values[0].el;
  m0 = mat2(vec2(x_35, -0.540302277f), vec2(0.540302277f, x_37));
  m1 = (m0 * m0);
  float x_45 = x_6.x_GLF_uniform_float_values[0].el;
  v = (vec2(x_45, x_45) * m1);
  float x_50 = v.x;
  float x_52 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_50 < x_52)) {
    float x_58 = x_6.x_GLF_uniform_float_values[0].el;
    float x_60 = x_6.x_GLF_uniform_float_values[1].el;
    float x_62 = x_6.x_GLF_uniform_float_values[1].el;
    float x_64 = x_6.x_GLF_uniform_float_values[0].el;
    x_GLF_color = vec4(x_58, x_60, x_62, x_64);
  } else {
    float x_67 = x_6.x_GLF_uniform_float_values[1].el;
    x_GLF_color = vec4(x_67, x_67, x_67, x_67);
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


