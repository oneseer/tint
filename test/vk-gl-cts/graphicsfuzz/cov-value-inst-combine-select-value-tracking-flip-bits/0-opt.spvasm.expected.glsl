#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int i = 0;
  int A[2] = int[2](0, 0);
  int a = 0;
  int x_30 = x_6.x_GLF_uniform_int_values[1].el;
  i = x_30;
  while (true) {
    int x_35 = i;
    int x_37 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_35 < x_37)) {
    } else {
      break;
    }
    A[i] = i;
    {
      i = (i + 1);
    }
  }
  int x_46 = x_6.x_GLF_uniform_int_values[1].el;
  int x_48 = A[x_46];
  int x_51 = x_6.x_GLF_uniform_int_values[2].el;
  int x_53 = A[x_51];
  a = min(~(x_48), ~(x_53));
  int x_57 = x_6.x_GLF_uniform_int_values[1].el;
  float x_58 = float(x_57);
  x_GLF_color = vec4(x_58, x_58, x_58, x_58);
  int x_60 = a;
  int x_62 = x_6.x_GLF_uniform_int_values[0].el;
  if ((x_60 == -(x_62))) {
    int x_68 = x_6.x_GLF_uniform_int_values[2].el;
    int x_71 = x_6.x_GLF_uniform_int_values[1].el;
    int x_74 = x_6.x_GLF_uniform_int_values[1].el;
    int x_77 = x_6.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_68), float(x_71), float(x_74), float(x_77));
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


