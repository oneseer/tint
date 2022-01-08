#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
};

int x_GLF_global_loop_count = 0;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[2];
} x_6;

void main_1() {
  x_GLF_global_loop_count = 0;
  while (true) {
    if ((x_GLF_global_loop_count < 100)) {
    } else {
      break;
    }
    x_GLF_global_loop_count = (x_GLF_global_loop_count + 1);
    if (((x_GLF_global_loop_count * x_GLF_global_loop_count) > 10)) {
      break;
    }
  }
  if ((x_GLF_global_loop_count == 4)) {
    int x_47 = x_6.x_GLF_uniform_int_values[0].el;
    int x_50 = x_6.x_GLF_uniform_int_values[1].el;
    int x_53 = x_6.x_GLF_uniform_int_values[1].el;
    int x_56 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_47), float(x_50), float(x_53), float(x_56));
  } else {
    int x_60 = x_6.x_GLF_uniform_int_values[1].el;
    float x_61 = float(x_60);
    x_GLF_color = vec4(x_61, x_61, x_61, x_61);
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


