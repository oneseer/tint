#version 310 es
precision mediump float;

struct S {
  int data;
};
struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
} x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void func_struct_S_i11_i1_(inout S s, inout int x) {
  int x_103 = x_9.x_GLF_uniform_int_values[1].el;
  int x_105 = x_9.x_GLF_uniform_int_values[0].el;
  if ((x_103 == x_105)) {
    return;
  }
  int x_109 = x;
  s.data = x_109;
  return;
}

void main_1() {
  int i = 0;
  S arr[10] = S[10](S(0), S(0), S(0), S(0), S(0), S(0), S(0), S(0), S(0), S(0));
  int index = 0;
  S param = S(0);
  int param_1 = 0;
  S param_2 = S(0);
  int param_3 = 0;
  i = 0;
  {
    for(; (i < 10); i = (i + 1)) {
      arr[i].data = 0;
    }
  }
  int x_51 = x_9.x_GLF_uniform_int_values[1].el;
  int x_53 = x_9.x_GLF_uniform_int_values[0].el;
  if ((x_51 == x_53)) {
    int x_58 = index;
    S x_60 = arr[x_58];
    param = x_60;
    param_1 = index;
    func_struct_S_i11_i1_(param, param_1);
    arr[x_58] = param;
  } else {
    int x_66 = x_9.x_GLF_uniform_int_values[0].el;
    S x_68 = arr[x_66];
    param_2 = x_68;
    int x_70 = x_9.x_GLF_uniform_int_values[1].el;
    param_3 = x_70;
    func_struct_S_i11_i1_(param_2, param_3);
    arr[x_66] = param_2;
  }
  int x_75 = x_9.x_GLF_uniform_int_values[0].el;
  int x_77 = arr[x_75].data;
  int x_79 = x_9.x_GLF_uniform_int_values[1].el;
  if ((x_77 == x_79)) {
    int x_85 = x_9.x_GLF_uniform_int_values[1].el;
    int x_88 = x_9.x_GLF_uniform_int_values[0].el;
    int x_91 = x_9.x_GLF_uniform_int_values[0].el;
    int x_94 = x_9.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_85), float(x_88), float(x_91), float(x_94));
  } else {
    int x_98 = x_9.x_GLF_uniform_int_values[0].el;
    float x_99 = float(x_98);
    x_GLF_color = vec4(x_99, x_99, x_99, x_99);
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


