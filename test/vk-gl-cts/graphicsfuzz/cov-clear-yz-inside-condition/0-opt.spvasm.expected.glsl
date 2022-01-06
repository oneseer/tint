#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct buf1 {
  float zero;
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_6;
layout (binding = 1) uniform buf1_1 {
  float zero;
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec2 v0 = vec2(0.0f, 0.0f);
  vec4 v1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 x_57 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  float x_32 = x_6.x_GLF_uniform_float_values[0].el;
  v0 = vec2(x_32, x_32);
  float x_35 = v0.x;
  vec4 x_36 = vec4(x_35, x_35, x_35, x_35);
  v1 = x_36;
  float x_38 = x_9.zero;
  float x_40 = x_6.x_GLF_uniform_float_values[0].el;
  if (!((x_38 == x_40))) {
    float x_46 = x_9.zero;
    float x_48 = x_6.x_GLF_uniform_float_values[1].el;
    if ((x_46 == x_48)) {
      return;
    }
    float x_53 = x_6.x_GLF_uniform_float_values[0].el;
    vec2 x_56 = (vec2(x_36.y, x_36.z) - vec2(x_53, x_53));
    x_57 = vec4(x_36.x, x_56.x, x_56.y, x_36.w);
    v1 = x_57;
  } else {
    discard;
  }
  x_GLF_color = x_57;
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


