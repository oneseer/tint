#version 310 es
precision mediump float;

struct S {
  int data;
};
struct buf1 {
  vec2 v1;
};
struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[5];
};

layout (binding = 1) uniform buf1_1 {
  vec2 v1;
} x_8;
layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[5];
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void func_struct_S_i11_(inout S s) {
  float x_166 = x_8.v1.x;
  float x_168 = x_8.v1.y;
  if ((x_166 > x_168)) {
    return;
  }
  int x_173 = x_10.x_GLF_uniform_int_values[0].el;
  s.data = x_173;
  return;
}

void main_1() {
  int i = 0;
  S arr[3] = S[3](S(0), S(0), S(0));
  int i_1 = 0;
  S param = S(0);
  int j = 0;
  bool x_132 = false;
  bool x_142 = false;
  bool x_133_phi = false;
  bool x_143_phi = false;
  int x_46 = x_10.x_GLF_uniform_int_values[2].el;
  i = x_46;
  while (true) {
    int x_51 = i;
    int x_53 = x_10.x_GLF_uniform_int_values[0].el;
    if ((x_51 < x_53)) {
    } else {
      break;
    }
    arr[i].data = i;
    {
      i = (i + 1);
    }
  }
  int x_62 = x_10.x_GLF_uniform_int_values[2].el;
  i_1 = x_62;
  while (true) {
    int x_67 = i_1;
    int x_69 = x_10.x_GLF_uniform_int_values[0].el;
    if ((x_67 < x_69)) {
    } else {
      break;
    }
    float x_73 = x_8.v1.x;
    float x_75 = x_8.v1.y;
    if ((x_73 > x_75)) {
      break;
    }
    int x_81 = arr[i_1].data;
    int x_83 = x_10.x_GLF_uniform_int_values[3].el;
    if ((x_81 == x_83)) {
      int x_88 = i_1;
      S x_90 = arr[x_88];
      param = x_90;
      func_struct_S_i11_(param);
      arr[x_88] = param;
    } else {
      int x_95 = x_10.x_GLF_uniform_int_values[2].el;
      j = x_95;
      while (true) {
        int x_100 = j;
        int x_102 = x_10.x_GLF_uniform_int_values[0].el;
        if ((x_100 < x_102)) {
        } else {
          break;
        }
        int x_107 = arr[j].data;
        int x_109 = x_10.x_GLF_uniform_int_values[4].el;
        if ((x_107 > x_109)) {
          discard;
        }
        {
          j = (j + 1);
        }
      }
    }
    {
      i_1 = (i_1 + 1);
    }
  }
  int x_118 = x_10.x_GLF_uniform_int_values[2].el;
  int x_120 = arr[x_118].data;
  int x_122 = x_10.x_GLF_uniform_int_values[2].el;
  bool x_123 = (x_120 == x_122);
  x_133_phi = x_123;
  if (x_123) {
    int x_127 = x_10.x_GLF_uniform_int_values[3].el;
    int x_129 = arr[x_127].data;
    int x_131 = x_10.x_GLF_uniform_int_values[0].el;
    x_132 = (x_129 == x_131);
    x_133_phi = x_132;
  }
  bool x_133 = x_133_phi;
  x_143_phi = x_133;
  if (x_133) {
    int x_137 = x_10.x_GLF_uniform_int_values[1].el;
    int x_139 = arr[x_137].data;
    int x_141 = x_10.x_GLF_uniform_int_values[1].el;
    x_142 = (x_139 == x_141);
    x_143_phi = x_142;
  }
  if (x_143_phi) {
    int x_148 = x_10.x_GLF_uniform_int_values[3].el;
    int x_151 = x_10.x_GLF_uniform_int_values[2].el;
    int x_154 = x_10.x_GLF_uniform_int_values[2].el;
    int x_157 = x_10.x_GLF_uniform_int_values[3].el;
    x_GLF_color = vec4(float(x_148), float(x_151), float(x_154), float(x_157));
  } else {
    int x_161 = x_10.x_GLF_uniform_int_values[2].el;
    float x_162 = float(x_161);
    x_GLF_color = vec4(x_162, x_162, x_162, x_162);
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


