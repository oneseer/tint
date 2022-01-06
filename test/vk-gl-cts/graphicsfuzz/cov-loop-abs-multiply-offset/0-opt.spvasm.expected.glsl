#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
} x_6;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f = 0.0f;
  int i = 0;
  bool x_66 = false;
  bool x_67_phi = false;
  float x_34 = x_6.x_GLF_uniform_float_values[0].el;
  f = x_34;
  int x_36 = x_9.x_GLF_uniform_int_values[1].el;
  i = x_36;
  while (true) {
    int x_41 = i;
    int x_43 = x_9.x_GLF_uniform_int_values[0].el;
    if ((x_41 < x_43)) {
    } else {
      break;
    }
    float x_47 = x_6.x_GLF_uniform_float_values[3].el;
    float x_49 = f;
    float x_53 = x_6.x_GLF_uniform_float_values[0].el;
    f = (abs((-(x_47) * x_49)) + x_53);
    {
      i = (i + 1);
    }
  }
  float x_57 = f;
  float x_59 = x_6.x_GLF_uniform_float_values[1].el;
  bool x_60 = (x_57 > x_59);
  x_67_phi = x_60;
  if (x_60) {
    float x_63 = f;
    float x_65 = x_6.x_GLF_uniform_float_values[2].el;
    x_66 = (x_63 < x_65);
    x_67_phi = x_66;
  }
  if (x_67_phi) {
    int x_72 = x_9.x_GLF_uniform_int_values[2].el;
    int x_75 = x_9.x_GLF_uniform_int_values[1].el;
    int x_78 = x_9.x_GLF_uniform_int_values[1].el;
    int x_81 = x_9.x_GLF_uniform_int_values[2].el;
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


