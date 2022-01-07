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
  int i = 0;
  int a[2] = int[2](0, 0);
  int x_32 = x_6.x_GLF_uniform_int_values[2].el;
  i = x_32;
  while (true) {
    int x_37 = i;
    int x_39 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_37 < x_39)) {
    } else {
      break;
    }
    int x_43 = x_6.x_GLF_uniform_int_values[1].el;
    int x_44 = i;
    int x_46 = x_6.x_GLF_uniform_int_values[3].el;
    int tint_symbol_2[2] = int[2](x_43, (ivec2(x_44, x_44) % ivec2(3, x_46)).y);
    a = tint_symbol_2;
    {
      i = (i + 1);
    }
  }
  int x_55 = x_6.x_GLF_uniform_int_values[2].el;
  int x_57 = a[x_55];
  int x_60 = x_6.x_GLF_uniform_int_values[1].el;
  int x_63 = x_6.x_GLF_uniform_int_values[1].el;
  int x_66 = x_6.x_GLF_uniform_int_values[2].el;
  int x_68 = a[x_66];
  x_GLF_color = vec4(float(x_57), float(x_60), float(x_63), float(x_68));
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
  main_out tint_symbol_3 = main_out(x_GLF_color);
  return tint_symbol_3;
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


