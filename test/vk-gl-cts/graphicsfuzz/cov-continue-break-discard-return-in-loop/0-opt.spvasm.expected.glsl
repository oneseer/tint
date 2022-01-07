#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
};
struct buf1 {
  int zero;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
} x_5;
layout (binding = 1) uniform buf1_1 {
  int zero;
} x_7;

void main_1() {
  int x_28 = x_5.x_GLF_uniform_int_values[0].el;
  int x_31 = x_5.x_GLF_uniform_int_values[1].el;
  int x_34 = x_5.x_GLF_uniform_int_values[1].el;
  int x_37 = x_5.x_GLF_uniform_int_values[0].el;
  x_GLF_color = vec4(float(x_28), float(x_31), float(x_34), float(x_37));
  while (true) {
    int x_45 = x_7.zero;
    int x_47 = x_5.x_GLF_uniform_int_values[0].el;
    if ((x_45 == x_47)) {
      {
        if (false) {
        } else {
          break;
        }
      }
      continue;
    }
    int x_52 = x_7.zero;
    int x_54 = x_5.x_GLF_uniform_int_values[2].el;
    if ((x_52 == x_54)) {
      break;
    }
    int x_59 = x_7.zero;
    int x_61 = x_5.x_GLF_uniform_int_values[3].el;
    if ((x_59 == x_61)) {
      discard;
    }
    return;
    {
      if (false) {
      } else {
        break;
      }
    }
  }
  int x_66 = x_5.x_GLF_uniform_int_values[1].el;
  float x_67 = float(x_66);
  x_GLF_color = vec4(x_67, x_67, x_67, x_67);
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


