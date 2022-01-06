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
  float a = 0.0f;
  int i = 0;
  float b = 0.0f;
  float c = 0.0f;
  float d = 0.0f;
  bool x_67 = false;
  bool x_68_phi = false;
  float x_37 = x_6.x_GLF_uniform_float_values[0].el;
  a = x_37;
  int x_39 = x_9.x_GLF_uniform_int_values[1].el;
  i = x_39;
  while (true) {
    int x_44 = i;
    int x_46 = x_9.x_GLF_uniform_int_values[0].el;
    if ((x_44 < x_46)) {
    } else {
      break;
    }
    b = a;
    c = b;
    d = asin(c);
    float x_54 = x_6.x_GLF_uniform_float_values[1].el;
    c = x_54;
    a = d;
    {
      i = (i + 1);
    }
  }
  float x_59 = x_6.x_GLF_uniform_float_values[2].el;
  bool x_61 = (x_59 < a);
  x_68_phi = x_61;
  if (x_61) {
    float x_64 = a;
    float x_66 = x_6.x_GLF_uniform_float_values[3].el;
    x_67 = (x_64 < x_66);
    x_68_phi = x_67;
  }
  if (x_68_phi) {
    int x_73 = x_9.x_GLF_uniform_int_values[2].el;
    int x_76 = x_9.x_GLF_uniform_int_values[1].el;
    int x_79 = x_9.x_GLF_uniform_int_values[1].el;
    int x_82 = x_9.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_73), float(x_76), float(x_79), float(x_82));
  } else {
    int x_86 = x_9.x_GLF_uniform_int_values[1].el;
    float x_87 = float(x_86);
    x_GLF_color = vec4(x_87, x_87, x_87, x_87);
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


