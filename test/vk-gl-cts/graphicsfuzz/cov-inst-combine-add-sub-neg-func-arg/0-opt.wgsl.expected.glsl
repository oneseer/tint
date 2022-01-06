vk-gl-cts/graphicsfuzz/cov-inst-combine-add-sub-neg-func-arg/0-opt.wgsl:54:3 warning: code is unreachable
  return 0;
  ^^^^^^

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[5];
};

layout (binding = 0) uniform buf0_1 {
  tint_padded_array_element x_GLF_uniform_int_values[5];
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int func_f1_(inout float f) {
  int a = 0;
  int b = 0;
  int i = 0;
  int x_60 = x_8.x_GLF_uniform_int_values[1].el;
  a = x_60;
  int x_62 = x_8.x_GLF_uniform_int_values[2].el;
  b = x_62;
  int x_64 = x_8.x_GLF_uniform_int_values[2].el;
  i = x_64;
  while (true) {
    int x_69 = i;
    int x_71 = x_8.x_GLF_uniform_int_values[4].el;
    if ((x_69 < x_71)) {
    } else {
      break;
    }
    int x_74 = a;
    int x_76 = x_8.x_GLF_uniform_int_values[3].el;
    if ((x_74 > x_76)) {
      break;
    }
    float x_80 = f;
    int x_84 = x_8.x_GLF_uniform_int_values[1].el;
    a = (((int(x_80) - 1) - x_84) + i);
    b = (b + 1);
    {
      i = (i + 1);
    }
  }
  int x_92 = b;
  int x_94 = x_8.x_GLF_uniform_int_values[0].el;
  if ((x_92 == x_94)) {
    int x_100 = x_8.x_GLF_uniform_int_values[1].el;
    return x_100;
  } else {
    int x_102 = x_8.x_GLF_uniform_int_values[2].el;
    return x_102;
  }
  return 0;
}

void main_1() {
  float param = 0.0f;
  param = 0.699999988f;
  int x_34 = func_f1_(param);
  int x_36 = x_8.x_GLF_uniform_int_values[1].el;
  if ((x_34 == x_36)) {
    int x_42 = x_8.x_GLF_uniform_int_values[1].el;
    int x_45 = x_8.x_GLF_uniform_int_values[2].el;
    int x_48 = x_8.x_GLF_uniform_int_values[2].el;
    int x_51 = x_8.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_42), float(x_45), float(x_48), float(x_51));
  } else {
    int x_55 = x_8.x_GLF_uniform_int_values[2].el;
    float x_56 = float(x_55);
    x_GLF_color = vec4(x_56, x_56, x_56, x_56);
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


