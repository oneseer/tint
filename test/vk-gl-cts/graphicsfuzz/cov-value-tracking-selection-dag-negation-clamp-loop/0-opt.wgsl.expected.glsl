#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[16];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[16];
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int ref[15] = int[15](0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  int i = 0;
  int data[15] = int[15](0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  int i_1 = 0;
  int i_2 = 0;
  int i_3 = 0;
  int x_46 = x_6.x_GLF_uniform_int_values[0].el;
  int x_48 = x_6.x_GLF_uniform_int_values[0].el;
  ref[x_46] = x_48;
  int x_51 = x_6.x_GLF_uniform_int_values[1].el;
  int x_53 = x_6.x_GLF_uniform_int_values[1].el;
  ref[x_51] = x_53;
  int x_56 = x_6.x_GLF_uniform_int_values[2].el;
  int x_58 = x_6.x_GLF_uniform_int_values[2].el;
  ref[x_56] = x_58;
  int x_61 = x_6.x_GLF_uniform_int_values[3].el;
  int x_63 = x_6.x_GLF_uniform_int_values[3].el;
  ref[x_61] = x_63;
  int x_66 = x_6.x_GLF_uniform_int_values[4].el;
  int x_68 = x_6.x_GLF_uniform_int_values[4].el;
  ref[x_66] = x_68;
  int x_71 = x_6.x_GLF_uniform_int_values[5].el;
  int x_73 = x_6.x_GLF_uniform_int_values[1].el;
  ref[x_71] = -(x_73);
  int x_77 = x_6.x_GLF_uniform_int_values[8].el;
  int x_79 = x_6.x_GLF_uniform_int_values[1].el;
  ref[x_77] = -(x_79);
  int x_83 = x_6.x_GLF_uniform_int_values[9].el;
  int x_85 = x_6.x_GLF_uniform_int_values[1].el;
  ref[x_83] = -(x_85);
  int x_89 = x_6.x_GLF_uniform_int_values[10].el;
  int x_91 = x_6.x_GLF_uniform_int_values[1].el;
  ref[x_89] = -(x_91);
  int x_95 = x_6.x_GLF_uniform_int_values[11].el;
  int x_97 = x_6.x_GLF_uniform_int_values[1].el;
  ref[x_95] = -(x_97);
  int x_101 = x_6.x_GLF_uniform_int_values[6].el;
  int x_103 = x_6.x_GLF_uniform_int_values[2].el;
  ref[x_101] = -(x_103);
  int x_107 = x_6.x_GLF_uniform_int_values[12].el;
  int x_109 = x_6.x_GLF_uniform_int_values[2].el;
  ref[x_107] = -(x_109);
  int x_113 = x_6.x_GLF_uniform_int_values[13].el;
  int x_115 = x_6.x_GLF_uniform_int_values[2].el;
  ref[x_113] = -(x_115);
  int x_119 = x_6.x_GLF_uniform_int_values[14].el;
  int x_121 = x_6.x_GLF_uniform_int_values[2].el;
  ref[x_119] = -(x_121);
  int x_125 = x_6.x_GLF_uniform_int_values[15].el;
  int x_127 = x_6.x_GLF_uniform_int_values[2].el;
  ref[x_125] = -(x_127);
  i = 0;
  while (true) {
    int x_134 = i;
    int x_136 = x_6.x_GLF_uniform_int_values[5].el;
    if ((x_134 < x_136)) {
    } else {
      break;
    }
    int x_139 = i;
    int x_140 = i;
    int x_142 = i;
    int x_145 = x_6.x_GLF_uniform_int_values[1].el;
    data[x_139] = ~(clamp(~(x_140), ~(x_142), x_145));
    {
      i = (i + 1);
    }
  }
  int x_152 = x_6.x_GLF_uniform_int_values[5].el;
  i_1 = x_152;
  while (true) {
    int x_157 = i_1;
    int x_159 = x_6.x_GLF_uniform_int_values[6].el;
    if ((x_157 < x_159)) {
    } else {
      break;
    }
    data[i_1] = ~(clamp(~(i_1), 0, 1));
    {
      i_1 = (i_1 + 1);
    }
  }
  int x_171 = x_6.x_GLF_uniform_int_values[6].el;
  i_2 = x_171;
  while (true) {
    int x_176 = i_2;
    int x_178 = x_6.x_GLF_uniform_int_values[7].el;
    if ((x_176 < x_178)) {
    } else {
      break;
    }
    data[i_2] = ~(clamp(i_2, 0, 1));
    {
      i_2 = (i_2 + 1);
    }
  }
  int x_189 = x_6.x_GLF_uniform_int_values[0].el;
  i_3 = x_189;
  while (true) {
    int x_194 = i_3;
    int x_196 = x_6.x_GLF_uniform_int_values[7].el;
    if ((x_194 < x_196)) {
    } else {
      break;
    }
    int x_201 = data[i_3];
    int x_204 = ref[i_3];
    if ((x_201 != x_204)) {
      int x_209 = x_6.x_GLF_uniform_int_values[0].el;
      float x_210 = float(x_209);
      x_GLF_color = vec4(x_210, x_210, x_210, x_210);
      return;
    }
    {
      i_3 = (i_3 + 1);
    }
  }
  int x_215 = x_6.x_GLF_uniform_int_values[1].el;
  int x_218 = x_6.x_GLF_uniform_int_values[0].el;
  int x_221 = x_6.x_GLF_uniform_int_values[0].el;
  int x_224 = x_6.x_GLF_uniform_int_values[1].el;
  x_GLF_color = vec4(float(x_215), float(x_218), float(x_221), float(x_224));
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


