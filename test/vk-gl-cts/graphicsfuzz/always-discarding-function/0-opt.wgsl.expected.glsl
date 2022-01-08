#version 310 es
precision mediump float;

struct tmp_struct {
  int nmb[1];
};
struct buf0 {
  vec2 injectionSwitch;
};

layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_11;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int x_24[1] = int[1](0);
  bool x_68 = false;
  int x_17 = 0;
  int x_18 = 0;
  int x_19 = 0;
  int x_20 = 0;
  bool x_69 = false;
  float tmp_float = 0.0f;
  vec3 color = vec3(0.0f, 0.0f, 0.0f);
  while (true) {
    int x_25 = 0;
    vec3 x_101 = vec3(0.0f, 0.0f, 0.0f);
    bool x_79_phi = false;
    int x_26_phi = 0;
    float x_75 = x_11.injectionSwitch.y;
    tmp_float = x_75;
    vec3 x_76 = vec3(x_75, x_75, x_75);
    color = x_76;
    int tint_symbol_2[1] = int[1](0);
    tmp_struct tint_symbol_3 = tmp_struct(tint_symbol_2);
    x_24 = tint_symbol_3.nmb;
    x_68 = false;
    x_79_phi = false;
    while (true) {
      int x_21_phi = 0;
      int x_25_phi = 0;
      bool x_93_phi = false;
      bool x_79 = x_79_phi;
      x_18 = 1;
      x_21_phi = 1;
      while (true) {
        int x_21 = x_21_phi;
        x_25_phi = 0;
        x_93_phi = x_79;
        if ((x_21 > 10)) {
        } else {
          break;
        }
        int x_22 = (x_21 - 1);
        x_19 = x_22;
        int x_23 = x_24[x_22];
        if ((x_23 == 1)) {
          x_68 = true;
          x_17 = 1;
          x_25_phi = 1;
          x_93_phi = true;
          break;
        }
        x_18 = x_22;
        {
          x_21_phi = x_22;
        }
      }
      x_25 = x_25_phi;
      bool x_93 = x_93_phi;
      x_26_phi = x_25;
      if (x_93) {
        break;
      }
      x_68 = true;
      x_17 = -1;
      x_26_phi = -1;
      break;
      {
        x_79_phi = false;
      }
    }
    int x_26 = x_26_phi;
    x_20 = x_26;
    if ((x_26 == -1)) {
      discard;
    } else {
      x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
      vec2 x_100 = (vec2(x_76.y, x_76.z) + vec2(1.0f, 1.0f));
      x_101 = vec3(x_76.x, x_100.x, x_100.y);
      color = x_101;
      float x_103 = x_11.injectionSwitch.x;
      if ((x_103 > 1.0f)) {
        x_69 = true;
        break;
      }
    }
    x_GLF_color = vec4(x_101.x, x_101.y, x_101.z, 1.0f);
    x_69 = true;
    break;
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


