#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
};

int x_GLF_global_loop_count = 0;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void func_() {
  int x_66_phi = 0;
  int x_62 = x_7.x_GLF_uniform_int_values[1].el;
  int x_64 = x_7.x_GLF_uniform_int_values[0].el;
  x_66_phi = x_64;
  while (true) {
    int x_67 = 0;
    int x_66 = x_66_phi;
    int x_70 = x_7.x_GLF_uniform_int_values[3].el;
    if ((x_66 < x_70)) {
    } else {
      break;
    }
    {
      x_GLF_global_loop_count = (x_GLF_global_loop_count + 1);
      x_67 = (x_66 + 1);
      x_66_phi = x_67;
    }
  }
  if ((x_62 < x_62)) {
    return;
  }
  return;
}

void main_1() {
  x_GLF_global_loop_count = 0;
  while (true) {
    if ((x_GLF_global_loop_count < 10)) {
    } else {
      break;
    }
    {
      x_GLF_global_loop_count = (x_GLF_global_loop_count + 1);
      func_();
    }
  }
  {
    for(; (x_GLF_global_loop_count < 10); x_GLF_global_loop_count = (x_GLF_global_loop_count + 1)) {
    }
  }
  int x_42 = x_GLF_global_loop_count;
  int x_44 = x_7.x_GLF_uniform_int_values[2].el;
  if ((x_42 == x_44)) {
    int x_50 = x_7.x_GLF_uniform_int_values[1].el;
    float x_51 = float(x_50);
    int x_53 = x_7.x_GLF_uniform_int_values[0].el;
    float x_54 = float(x_53);
    x_GLF_color = vec4(x_51, x_54, x_54, x_51);
  } else {
    int x_57 = x_7.x_GLF_uniform_int_values[0].el;
    float x_58 = float(x_57);
    x_GLF_color = vec4(x_58, x_58, x_58, x_58);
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


