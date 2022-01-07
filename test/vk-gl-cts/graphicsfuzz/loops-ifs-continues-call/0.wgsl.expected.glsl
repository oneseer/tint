#version 310 es
precision mediump float;

struct BinarySearchObject {
  int prime_numbers[10];
};
struct buf0 {
  vec2 injectionSwitch;
};

layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int binarySearch_struct_BinarySearchObject_i1_10_1_(inout BinarySearchObject obj) {
  int m = 0;
  while (true) {
    float x_91 = x_8.injectionSwitch.x;
    if ((x_91 > 1.0f)) {
    } else {
      break;
    }
    float x_95 = x_8.injectionSwitch.x;
    m = int(x_95);
    int x_15 = obj.prime_numbers[m];
    if ((x_15 == 1)) {
      return 1;
    }
  }
  return 1;
}

void main_1() {
  int i = 0;
  BinarySearchObject obj_1 = BinarySearchObject(int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
  BinarySearchObject param = BinarySearchObject(int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
  i = 0;
  {
    for(; (i < 10); i = (i + 1)) {
      if ((i != 3)) {
        int x_18 = i;
        float x_67 = x_8.injectionSwitch.x;
        if (((x_18 - int(x_67)) == 4)) {
          obj_1.prime_numbers[i] = 11;
        } else {
          if ((i == 6)) {
            obj_1.prime_numbers[i] = 17;
          }
          continue;
        }
      }
      while (true) {
        {
          float x_82 = x_8.injectionSwitch.y;
          if ((0.0f > x_82)) {
          } else {
            break;
          }
        }
      }
    }
  }
  param = obj_1;
  int x_26 = binarySearch_struct_BinarySearchObject_i1_10_1_(param);
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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


