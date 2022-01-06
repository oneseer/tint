#version 310 es
precision mediump float;

struct struct_base {
  int data;
  int leftIndex;
  int rightIndex;
};
struct buf0 {
  vec2 injectionSwitch;
};

struct_base struct_array[3] = struct_base[3](struct_base(0, 0, 0), struct_base(0, 0, 0), struct_base(0, 0, 0));
layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int index = 0;
  struct_base tint_symbol_2 = struct_base(1, 1, 1);
  struct_base tint_symbol_3 = struct_base(1, 1, 1);
  struct_base tint_symbol_4 = struct_base(1, 1, 1);
  struct_base tint_symbol_5[3] = struct_base[3](tint_symbol_2, tint_symbol_3, tint_symbol_4);
  struct_array = tint_symbol_5;
  index = 1;
  struct_array[1].rightIndex = 1;
  int x_39 = struct_array[1].leftIndex;
  if ((x_39 == 1)) {
    float x_45 = x_8.injectionSwitch.x;
    int x_48 = struct_array[int(x_45)].rightIndex;
    index = x_48;
  } else {
    float x_50 = x_8.injectionSwitch.y;
    int x_53 = struct_array[int(x_50)].leftIndex;
    index = x_53;
  }
  int x_55 = struct_array[1].leftIndex;
  if ((x_55 == 1)) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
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
  main_out tint_symbol_6 = main_out(x_GLF_color);
  return tint_symbol_6;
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


