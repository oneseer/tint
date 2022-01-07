#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
};

int x_GLF_global_loop_count = 0;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
} x_7;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[3];
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f = 0.0f;
  int i = 0;
  x_GLF_global_loop_count = 0;
  float x_36 = x_7.x_GLF_uniform_float_values[1].el;
  f = x_36;
  int x_38 = x_10.x_GLF_uniform_int_values[1].el;
  i = x_38;
  while (true) {
    int x_43 = i;
    int x_45 = x_10.x_GLF_uniform_int_values[2].el;
    if ((x_43 < x_45)) {
    } else {
      break;
    }
    float x_48 = f;
    float x_50 = x_7.x_GLF_uniform_float_values[1].el;
    if ((x_48 > x_50)) {
    }
    f = 1.0f;
    float x_55 = x_7.x_GLF_uniform_float_values[2].el;
    f = ((1.0f - clamp(x_55, 1.0f, f)) + float(i));
    {
      i = (i + 1);
    }
  }
  float x_64 = f;
  float x_66 = x_7.x_GLF_uniform_float_values[0].el;
  if ((x_64 == x_66)) {
    int x_72 = x_10.x_GLF_uniform_int_values[0].el;
    int x_75 = x_10.x_GLF_uniform_int_values[1].el;
    int x_78 = x_10.x_GLF_uniform_int_values[1].el;
    int x_81 = x_10.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_72), float(x_75), float(x_78), float(x_81));
  } else {
    int x_85 = x_10.x_GLF_uniform_int_values[1].el;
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


