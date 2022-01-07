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
  int i = 0;
  int x_27 = x_6.x_GLF_uniform_int_values[3].el;
  a = x_27;
  i = 0;
  {
    for(; (i < 3); i = (i + 1)) {
      int x_35 = i;
      int x_37 = x_6.x_GLF_uniform_int_values[1].el;
      if ((x_35 == x_37)) {
        a = (a + 1);
      } else {
        a = (a / i);
      }
    }
  }
  int x_49 = a;
  int x_51 = x_6.x_GLF_uniform_int_values[2].el;
  if ((x_49 == x_51)) {
    int x_57 = x_6.x_GLF_uniform_int_values[0].el;
    int x_60 = x_6.x_GLF_uniform_int_values[1].el;
    int x_63 = x_6.x_GLF_uniform_int_values[1].el;
    int x_66 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_57), float(x_60), float(x_63), float(x_66));
  } else {
    int x_70 = x_6.x_GLF_uniform_int_values[1].el;
    float x_71 = float(x_70);
    x_GLF_color = vec4(x_71, x_71, x_71, x_71);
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


