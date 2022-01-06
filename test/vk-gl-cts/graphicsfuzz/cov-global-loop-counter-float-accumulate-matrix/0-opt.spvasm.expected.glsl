#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[18];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
};
struct buf2 {
  int one;
};

int x_GLF_global_loop_count = 0;
layout (binding = 1) uniform buf1_1 {
  tint_padded_array_element x_GLF_uniform_float_values[18];
} x_7;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
} x_12;
layout (binding = 2) uniform buf2_1 {
  int one;
} x_15;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  mat4 m = mat4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  vec4 v = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  float f = 0.0f;
  int a = 0;
  int b = 0;
  float zero = 0.0f;
  x_GLF_global_loop_count = 0;
  float x_62 = x_7.x_GLF_uniform_float_values[1].el;
  float x_64 = x_7.x_GLF_uniform_float_values[2].el;
  float x_66 = x_7.x_GLF_uniform_float_values[3].el;
  float x_68 = x_7.x_GLF_uniform_float_values[4].el;
  float x_70 = x_7.x_GLF_uniform_float_values[5].el;
  float x_72 = x_7.x_GLF_uniform_float_values[6].el;
  float x_74 = x_7.x_GLF_uniform_float_values[7].el;
  float x_76 = x_7.x_GLF_uniform_float_values[8].el;
  float x_78 = x_7.x_GLF_uniform_float_values[9].el;
  float x_80 = x_7.x_GLF_uniform_float_values[10].el;
  float x_82 = x_7.x_GLF_uniform_float_values[11].el;
  float x_84 = x_7.x_GLF_uniform_float_values[12].el;
  float x_86 = x_7.x_GLF_uniform_float_values[13].el;
  float x_88 = x_7.x_GLF_uniform_float_values[14].el;
  float x_90 = x_7.x_GLF_uniform_float_values[15].el;
  float x_92 = x_7.x_GLF_uniform_float_values[16].el;
  m = mat4(vec4(x_62, x_64, x_66, x_68), vec4(x_70, x_72, x_74, x_76), vec4(x_78, x_80, x_82, x_84), vec4(x_86, x_88, x_90, x_92));
  float x_99 = x_7.x_GLF_uniform_float_values[1].el;
  float x_101 = x_7.x_GLF_uniform_float_values[2].el;
  float x_103 = x_7.x_GLF_uniform_float_values[3].el;
  float x_105 = x_7.x_GLF_uniform_float_values[4].el;
  v = vec4(x_99, x_101, x_103, x_105);
  float x_108 = x_7.x_GLF_uniform_float_values[1].el;
  f = x_108;
  int x_110 = x_12.x_GLF_uniform_int_values[0].el;
  a = x_110;
  {
    for(; (x_GLF_global_loop_count < 10); a = (a + 1)) {
      x_GLF_global_loop_count = (x_GLF_global_loop_count + 1);
      int x_121 = clamp(a, 0, 3);
      float x_123 = x_7.x_GLF_uniform_float_values[1].el;
      float x_125 = v[x_121];
      v[x_121] = (x_125 + x_123);
      int x_129 = x_12.x_GLF_uniform_int_values[2].el;
      b = x_129;
      {
        for(; (x_GLF_global_loop_count < 10); b = (b - 1)) {
          x_GLF_global_loop_count = (x_GLF_global_loop_count + 1);
          float x_142 = v[clamp(b, 0, 3)];
          float x_147 = m[clamp(b, 0, 3)][a];
          f = (f + (x_142 * x_147));
        }
      }
      int x_153 = a;
      float x_156 = x_7.x_GLF_uniform_float_values[1].el;
      m[1][clamp(x_153, 0, 3)] = x_156;
      int x_159 = x_15.one;
      int x_161 = x_12.x_GLF_uniform_int_values[0].el;
      if ((x_159 == x_161)) {
        discard;
      }
      int x_166 = x_15.one;
      int x_168 = x_12.x_GLF_uniform_int_values[1].el;
      if ((x_166 == x_168)) {
        discard;
      }
    }
  }
  float x_175 = x_7.x_GLF_uniform_float_values[0].el;
  zero = x_175;
  float x_176 = f;
  float x_178 = x_7.x_GLF_uniform_float_values[17].el;
  if (!((x_176 == x_178))) {
    float x_183 = x_7.x_GLF_uniform_float_values[1].el;
    zero = x_183;
  }
  float x_184 = f;
  float x_185 = zero;
  int x_187 = x_12.x_GLF_uniform_int_values[0].el;
  x_GLF_color = vec4(x_184, x_185, float(x_187), f);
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


