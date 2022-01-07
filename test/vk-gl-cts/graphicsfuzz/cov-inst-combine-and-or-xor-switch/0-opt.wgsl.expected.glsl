#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[5];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[5];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int count0 = 0;
  int count1 = 0;
  int i = 0;
  int x_29 = x_6.x_GLF_uniform_int_values[2].el;
  count0 = x_29;
  int x_31 = x_6.x_GLF_uniform_int_values[2].el;
  count1 = x_31;
  int x_33 = x_6.x_GLF_uniform_int_values[2].el;
  i = x_33;
  while (true) {
    int x_38 = i;
    int x_40 = x_6.x_GLF_uniform_int_values[4].el;
    if ((x_38 < x_40)) {
    } else {
      break;
    }
    switch(i) {
      case 0:
      case 1: {
        count0 = (count0 + 1);
        /* fallthrough */
      }
      case 2:
      case 3: {
        count1 = (count1 + 1);
        break;
      }
      default: {
        break;
      }
    }
    {
      i = (i + 1);
    }
  }
  int x_53 = count1;
  int x_55 = x_6.x_GLF_uniform_int_values[0].el;
  if ((x_53 == x_55)) {
    int x_61 = x_6.x_GLF_uniform_int_values[3].el;
    int x_64 = x_6.x_GLF_uniform_int_values[2].el;
    int x_67 = x_6.x_GLF_uniform_int_values[2].el;
    int x_70 = x_6.x_GLF_uniform_int_values[3].el;
    x_GLF_color = vec4(float(x_61), float(x_64), float(x_67), float(x_70));
  } else {
    int x_74 = x_6.x_GLF_uniform_int_values[2].el;
    float x_75 = float(x_74);
    x_GLF_color = vec4(x_75, x_75, x_75, x_75);
  }
  int x_77 = count0;
  int x_79 = x_6.x_GLF_uniform_int_values[1].el;
  if ((x_77 != x_79)) {
    int x_84 = x_6.x_GLF_uniform_int_values[2].el;
    float x_85 = float(x_84);
    x_GLF_color = vec4(x_85, x_85, x_85, x_85);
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


