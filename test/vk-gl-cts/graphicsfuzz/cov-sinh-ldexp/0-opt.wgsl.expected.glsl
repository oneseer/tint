#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
} x_6;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec2 v1 = vec2(0.0f, 0.0f);
  ivec2 v2 = ivec2(0, 0);
  vec2 v3 = vec2(0.0f, 0.0f);
  bool x_66 = false;
  bool x_67_phi = false;
  float x_41 = x_6.x_GLF_uniform_float_values[2].el;
  float x_43 = x_6.x_GLF_uniform_float_values[3].el;
  v1 = sinh(vec2(x_41, x_43));
  int x_47 = x_9.x_GLF_uniform_int_values[0].el;
  v2 = ivec2(x_47, -3000);
  v3 = ldexp(v1, v2);
  float x_53 = v3.y;
  x_GLF_color = vec4(x_53, x_53, x_53, x_53);
  float x_56 = v3.x;
  float x_58 = x_6.x_GLF_uniform_float_values[0].el;
  bool x_59 = (x_56 > x_58);
  x_67_phi = x_59;
  if (x_59) {
    float x_63 = v3.x;
    float x_65 = x_6.x_GLF_uniform_float_values[1].el;
    x_66 = (x_63 < x_65);
    x_67_phi = x_66;
  }
  if (x_67_phi) {
    int x_72 = x_9.x_GLF_uniform_int_values[0].el;
    int x_75 = x_9.x_GLF_uniform_int_values[1].el;
    int x_78 = x_9.x_GLF_uniform_int_values[1].el;
    int x_81 = x_9.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_72), float(x_75), float(x_78), float(x_81));
  } else {
    int x_85 = x_9.x_GLF_uniform_int_values[1].el;
    float x_86 = float(x_85);
    x_GLF_color = vec4(x_86, x_86, x_86, x_86);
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


