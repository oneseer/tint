#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[3];
};

layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
} x_6;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[3];
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float sums[2] = float[2](0.0f, 0.0f);
  int a = 0;
  int b = 0;
  int c = 0;
  int d = 0;
  mat2 indexable = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  mat2 indexable_1 = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  bool x_158 = false;
  bool x_159_phi = false;
  int x_16 = x_6.x_GLF_uniform_int_values[1].el;
  float x_85 = x_8.x_GLF_uniform_float_values[0].el;
  sums[x_16] = -(x_85);
  int x_18 = x_6.x_GLF_uniform_int_values[2].el;
  float x_90 = x_8.x_GLF_uniform_float_values[0].el;
  sums[x_18] = -(x_90);
  int x_19 = x_6.x_GLF_uniform_int_values[1].el;
  a = x_19;
  while (true) {
    int x_20 = a;
    int x_21 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_20 < x_21)) {
    } else {
      break;
    }
    int x_22 = x_6.x_GLF_uniform_int_values[1].el;
    b = x_22;
    while (true) {
      int x_23 = b;
      int x_24 = x_6.x_GLF_uniform_int_values[3].el;
      if ((x_23 < x_24)) {
      } else {
        break;
      }
      int x_25 = x_6.x_GLF_uniform_int_values[1].el;
      c = x_25;
      {
        for(; (c <= a); c = (c + 1)) {
          int x_28 = x_6.x_GLF_uniform_int_values[1].el;
          d = x_28;
          while (true) {
            int x_29 = d;
            int x_30 = x_6.x_GLF_uniform_int_values[3].el;
            if ((x_29 < x_30)) {
            } else {
              break;
            }
            int x_31 = a;
            int x_32 = x_6.x_GLF_uniform_int_values[2].el;
            float x_125 = float(x_32);
            int x_33 = c;
            int x_34 = x_6.x_GLF_uniform_int_values[2].el;
            indexable = mat2(vec2(x_125, 0.0f), vec2(0.0f, x_125));
            float x_131 = indexable[x_33][x_34];
            sums[x_31] = x_131;
            int x_35 = a;
            int x_36 = x_6.x_GLF_uniform_int_values[2].el;
            float x_134 = float(x_36);
            int x_37 = c;
            int x_38 = x_6.x_GLF_uniform_int_values[2].el;
            indexable_1 = mat2(vec2(x_134, 0.0f), vec2(0.0f, x_134));
            float x_140 = indexable_1[x_37][x_38];
            float x_142 = sums[x_35];
            sums[x_35] = (x_142 + x_140);
            {
              d = (d + 1);
            }
          }
        }
      }
      {
        b = (b + 1);
      }
    }
    {
      a = (a + 1);
    }
  }
  int x_47 = x_6.x_GLF_uniform_int_values[1].el;
  float x_147 = sums[x_47];
  float x_149 = x_8.x_GLF_uniform_float_values[1].el;
  bool x_150 = (x_147 == x_149);
  x_159_phi = x_150;
  if (x_150) {
    int x_48 = x_6.x_GLF_uniform_int_values[2].el;
    float x_155 = sums[x_48];
    float x_157 = x_8.x_GLF_uniform_float_values[2].el;
    x_158 = (x_155 == x_157);
    x_159_phi = x_158;
  }
  if (x_159_phi) {
    int x_49 = x_6.x_GLF_uniform_int_values[2].el;
    int x_50 = x_6.x_GLF_uniform_int_values[1].el;
    int x_51 = x_6.x_GLF_uniform_int_values[1].el;
    int x_52 = x_6.x_GLF_uniform_int_values[2].el;
    x_GLF_color = vec4(float(x_49), float(x_50), float(x_51), float(x_52));
  } else {
    int x_53 = x_6.x_GLF_uniform_int_values[1].el;
    float x_173 = float(x_53);
    x_GLF_color = vec4(x_173, x_173, x_173, x_173);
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


