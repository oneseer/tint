#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_float_values[2];
} x_6;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 v0 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 v1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int a = 0;
  int c = 0;
  float x_41 = x_6.x_GLF_uniform_float_values[1].el;
  v0 = vec4(x_41, x_41, x_41, x_41);
  float x_44 = x_6.x_GLF_uniform_float_values[0].el;
  v1 = vec4(x_44, x_44, x_44, x_44);
  int x_47 = x_10.x_GLF_uniform_int_values[1].el;
  a = x_47;
  while (true) {
    int x_52 = a;
    int x_54 = x_10.x_GLF_uniform_int_values[0].el;
    if ((x_52 < x_54)) {
    } else {
      break;
    }
    int x_58 = x_10.x_GLF_uniform_int_values[3].el;
    c = x_58;
    while (true) {
      int x_63 = c;
      int x_65 = x_10.x_GLF_uniform_int_values[2].el;
      if ((x_63 < x_65)) {
      } else {
        break;
      }
      int x_69 = clamp(c, 0, 3);
      float x_71 = x_6.x_GLF_uniform_float_values[1].el;
      float x_73 = v0[x_69];
      v0[x_69] = (x_73 - x_71);
      int x_77 = x_10.x_GLF_uniform_int_values[1].el;
      int x_79 = x_10.x_GLF_uniform_int_values[3].el;
      if ((x_77 == x_79)) {
        int x_83 = a;
        float x_85 = x_6.x_GLF_uniform_float_values[1].el;
        float x_87 = x_6.x_GLF_uniform_float_values[1].el;
        float x_89 = x_6.x_GLF_uniform_float_values[1].el;
        v1[x_83] = smoothstep(vec4(x_85, x_87, x_89, 3.0f), vec4(1.0f, 1.0f, 1.0f, 1.0f), v0)[a];
      }
      {
        c = (c + 1);
      }
    }
    {
      a = (a + 1);
    }
  }
  float x_101 = v1.x;
  float x_103 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_101 == x_103)) {
    int x_109 = x_10.x_GLF_uniform_int_values[1].el;
    int x_112 = x_10.x_GLF_uniform_int_values[3].el;
    int x_115 = x_10.x_GLF_uniform_int_values[3].el;
    int x_118 = x_10.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_109), float(x_112), float(x_115), float(x_118));
  } else {
    int x_122 = x_10.x_GLF_uniform_int_values[3].el;
    float x_123 = float(x_122);
    x_GLF_color = vec4(x_123, x_123, x_123, x_123);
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


