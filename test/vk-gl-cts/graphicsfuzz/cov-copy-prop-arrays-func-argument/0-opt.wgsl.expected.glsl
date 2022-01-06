#version 310 es
precision mediump float;

struct Array {
  int values[2];
};
struct buf0 {
  int zero;
};

layout (binding = 0) uniform buf0_1 {
  int zero;
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  bool x_50 = false;
  int x_15 = 0;
  int x_16 = 0;
  Array param = Array(int[2](0, 0));
  int x_19 = 0;
  int x_20_phi = 0;
  int tint_symbol_2[2] = int[2](0, 0);
  Array tint_symbol_3 = Array(tint_symbol_2);
  param = tint_symbol_3;
  x_50 = false;
  while (true) {
    int x_19_phi = 0;
    bool x_63_phi = false;
    while (true) {
      int x_17 = x_8.zero;
      int x_18 = param.values[x_17];
      if ((x_18 == 1)) {
        x_50 = true;
        x_15 = 1;
        x_19_phi = 1;
        x_63_phi = true;
        break;
      }
      x_19_phi = 0;
      x_63_phi = false;
      break;
    }
    x_19 = x_19_phi;
    bool x_63 = x_63_phi;
    x_20_phi = x_19;
    if (x_63) {
      break;
    }
    x_50 = true;
    x_15 = 1;
    x_20_phi = 1;
    break;
  }
  int x_20 = x_20_phi;
  x_16 = x_20;
  if ((x_20 == 1)) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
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
  main_out tint_symbol_4 = main_out(x_GLF_color);
  return tint_symbol_4;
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


