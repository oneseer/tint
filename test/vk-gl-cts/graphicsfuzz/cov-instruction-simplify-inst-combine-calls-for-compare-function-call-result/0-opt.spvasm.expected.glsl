#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[12];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[12];
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int f_i1_(inout int a) {
  int i = 0;
  int x_16 = x_8.x_GLF_uniform_int_values[0].el;
  i = x_16;
  while (true) {
    int x_17 = i;
    int x_18 = x_8.x_GLF_uniform_int_values[6].el;
    if ((x_17 < x_18)) {
    } else {
      break;
    }
    int x_19 = i;
    int x_20 = x_8.x_GLF_uniform_int_values[2].el;
    if ((x_19 > x_20)) {
      int x_21 = a;
      return x_21;
    }
    {
      i = (i + 1);
    }
  }
  int x_24 = x_8.x_GLF_uniform_int_values[0].el;
  return x_24;
}

void main_1() {
  int ref[10] = int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  int i_1 = 0;
  int a_1[10] = int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  int param = 0;
  int param_1 = 0;
  int i_2 = 0;
  int x_25 = x_8.x_GLF_uniform_int_values[0].el;
  int x_26 = x_8.x_GLF_uniform_int_values[1].el;
  ref[x_25] = x_26;
  int x_27 = x_8.x_GLF_uniform_int_values[11].el;
  int x_28 = x_8.x_GLF_uniform_int_values[2].el;
  ref[x_27] = x_28;
  int x_29 = x_8.x_GLF_uniform_int_values[1].el;
  int x_30 = x_8.x_GLF_uniform_int_values[3].el;
  ref[x_29] = x_30;
  int x_31 = x_8.x_GLF_uniform_int_values[2].el;
  int x_32 = x_8.x_GLF_uniform_int_values[4].el;
  ref[x_31] = x_32;
  int x_33 = x_8.x_GLF_uniform_int_values[3].el;
  int x_34 = x_8.x_GLF_uniform_int_values[5].el;
  ref[x_33] = x_34;
  int x_35 = x_8.x_GLF_uniform_int_values[4].el;
  int x_36 = x_8.x_GLF_uniform_int_values[6].el;
  ref[x_35] = x_36;
  int x_37 = x_8.x_GLF_uniform_int_values[5].el;
  int x_38 = x_8.x_GLF_uniform_int_values[7].el;
  ref[x_37] = x_38;
  int x_39 = x_8.x_GLF_uniform_int_values[8].el;
  int x_40 = x_8.x_GLF_uniform_int_values[8].el;
  ref[x_39] = x_40;
  int x_41 = x_8.x_GLF_uniform_int_values[9].el;
  int x_42 = x_8.x_GLF_uniform_int_values[9].el;
  ref[x_41] = x_42;
  int x_43 = x_8.x_GLF_uniform_int_values[10].el;
  int x_44 = x_8.x_GLF_uniform_int_values[10].el;
  ref[x_43] = x_44;
  int x_45 = x_8.x_GLF_uniform_int_values[0].el;
  i_1 = x_45;
  while (true) {
    int x_46 = i_1;
    int x_47 = x_8.x_GLF_uniform_int_values[6].el;
    if ((x_46 < x_47)) {
    } else {
      break;
    }
    a_1[i_1] = i_1;
    int x_50 = i_1;
    int x_51 = x_8.x_GLF_uniform_int_values[6].el;
    int x_52 = x_8.x_GLF_uniform_int_values[1].el;
    if ((x_50 < (x_51 / x_52))) {
      int x_54 = i_1;
      int x_55 = i_1;
      int x_56 = x_8.x_GLF_uniform_int_values[1].el;
      a_1[x_54] = (x_55 + x_56);
      int x_58 = i_1;
      int x_59 = x_8.x_GLF_uniform_int_values[6].el;
      if ((x_58 < x_59)) {
        {
          i_1 = (i_1 + 1);
        }
        continue;
      }
      int x_60 = i_1;
      int x_61 = i_1;
      int x_62 = x_8.x_GLF_uniform_int_values[8].el;
      a_1[x_60] = (x_61 + x_62);
      int x_65 = a_1[i_1];
      param = x_65;
      int x_66 = f_i1_(param);
      int x_67 = x_8.x_GLF_uniform_int_values[8].el;
      if ((x_66 < x_67)) {
        int x_182_save = i_1;
        int x_69 = a_1[x_182_save];
        a_1[x_182_save] = (x_69 - 1);
      }
    } else {
      int x_72 = a_1[i_1];
      param_1 = x_72;
      int x_73 = f_i1_(param_1);
      int x_74 = x_8.x_GLF_uniform_int_values[8].el;
      if ((x_73 < x_74)) {
        int x_75 = i_1;
        int x_76 = x_8.x_GLF_uniform_int_values[4].el;
        int x_77 = a_1[x_75];
        a_1[x_75] = (x_77 + x_76);
      }
    }
    {
      i_1 = (i_1 + 1);
    }
  }
  int x_81 = x_8.x_GLF_uniform_int_values[0].el;
  i_2 = x_81;
  while (true) {
    int x_82 = i_2;
    int x_83 = x_8.x_GLF_uniform_int_values[6].el;
    if ((x_82 < x_83)) {
    } else {
      break;
    }
    int x_85 = a_1[i_2];
    int x_87 = ref[i_2];
    if ((x_85 != x_87)) {
      int x_88 = x_8.x_GLF_uniform_int_values[0].el;
      float x_205 = float(x_88);
      x_GLF_color = vec4(x_205, x_205, x_205, x_205);
      return;
    }
    {
      i_2 = (i_2 + 1);
    }
  }
  int x_91 = x_8.x_GLF_uniform_int_values[11].el;
  int x_92 = x_8.x_GLF_uniform_int_values[0].el;
  int x_93 = x_8.x_GLF_uniform_int_values[0].el;
  int x_94 = x_8.x_GLF_uniform_int_values[11].el;
  x_GLF_color = vec4(float(x_91), float(x_92), float(x_93), float(x_94));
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


