#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int a = 0;
  int b = 0;
  int c = 0;
  bool x_65 = false;
  bool x_66_phi = false;
  int x_29 = x_6.x_GLF_uniform_int_values[0].el;
  a = x_29;
  int x_31 = x_6.x_GLF_uniform_int_values[1].el;
  b = x_31;
  int x_33 = x_6.x_GLF_uniform_int_values[2].el;
  c = x_33;
  while (true) {
    if ((a < b)) {
    } else {
      break;
    }
    a = (a + 1);
    int x_44 = c;
    int x_46 = x_6.x_GLF_uniform_int_values[2].el;
    if ((x_44 == x_46)) {
      int x_52 = x_6.x_GLF_uniform_int_values[3].el;
      c = (c * x_52);
    } else {
      if (true) {
        continue;
      }
    }
  }
  bool x_59 = (a == b);
  x_66_phi = x_59;
  if (x_59) {
    int x_62 = c;
    int x_64 = x_6.x_GLF_uniform_int_values[3].el;
    x_65 = (x_62 == x_64);
    x_66_phi = x_65;
  }
  if (x_66_phi) {
    int x_71 = x_6.x_GLF_uniform_int_values[2].el;
    int x_74 = x_6.x_GLF_uniform_int_values[0].el;
    int x_77 = x_6.x_GLF_uniform_int_values[0].el;
    int x_80 = x_6.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_71), float(x_74), float(x_77), float(x_80));
  } else {
    int x_84 = x_6.x_GLF_uniform_int_values[0].el;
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


