#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float a = 0.0f;
  float x_30 = x_6.x_GLF_uniform_float_values[1].el;
  a = x_30;
  float x_32 = x_6.x_GLF_uniform_float_values[3].el;
  float x_34 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_32 > x_34)) {
    float x_39 = x_6.x_GLF_uniform_float_values[0].el;
    a = (a + x_39);
    float x_42 = a;
    x_GLF_color = vec4(x_42, x_42, x_42, x_42);
    float x_45 = x_6.x_GLF_uniform_float_values[3].el;
    float x_47 = x_6.x_GLF_uniform_float_values[1].el;
    if ((x_45 > x_47)) {
      float x_52 = x_GLF_color.x;
      a = (a + x_52);
      float x_56 = x_6.x_GLF_uniform_float_values[2].el;
      x_GLF_color = vec4(x_56, x_56, x_56, x_56);
    }
  }
  x_GLF_color = vec4(a, 0.0f, 0.0f, 1.0f);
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


