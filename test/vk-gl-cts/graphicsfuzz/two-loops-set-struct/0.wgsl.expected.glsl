#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};
struct StructType {
  vec3 col;
  bvec4 bbbb;
};

layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_5;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  StructType x_33 = StructType(vec3(0.0f, 0.0f, 0.0f), bvec4(false, false, false, false));
  int x_38 = 0;
  StructType x_42 = StructType(vec3(0.0f, 0.0f, 0.0f), bvec4(false, false, false, false));
  StructType x_33_phi = StructType(vec3(0.0f, 0.0f, 0.0f), bvec4(false, false, false, false));
  int x_9_phi = 0;
  StructType x_42_phi = StructType(vec3(0.0f, 0.0f, 0.0f), bvec4(false, false, false, false));
  int x_10_phi = 0;
  StructType tint_symbol_2 = StructType(vec3(0.0f, 0.0f, 0.0f), bvec4(false, false, false, false));
  x_33_phi = tint_symbol_2;
  x_9_phi = 0;
  while (true) {
    StructType x_34 = StructType(vec3(0.0f, 0.0f, 0.0f), bvec4(false, false, false, false));
    int x_7 = 0;
    x_33 = x_33_phi;
    int x_9 = x_9_phi;
    float x_37 = x_5.injectionSwitch.y;
    x_38 = int(x_37);
    if ((x_9 < x_38)) {
    } else {
      break;
    }
    {
      x_34 = x_33;
      x_34.col = vec3(1.0f, 0.0f, 0.0f);
      x_7 = (x_9 + 1);
      x_33_phi = x_34;
      x_9_phi = x_7;
    }
  }
  x_42_phi = x_33;
  x_10_phi = 0;
  while (true) {
    StructType x_43 = StructType(vec3(0.0f, 0.0f, 0.0f), bvec4(false, false, false, false));
    int x_8 = 0;
    x_42 = x_42_phi;
    int x_10 = x_10_phi;
    if ((x_10 < x_38)) {
    } else {
      break;
    }
    {
      x_43 = x_42;
      x_43.col = vec3(1.0f, 0.0f, 0.0f);
      x_8 = (x_10 + 1);
      x_42_phi = x_43;
      x_10_phi = x_8;
    }
  }
  vec3 x_47 = x_42.col;
  x_GLF_color = vec4(x_47.x, x_47.y, x_47.z, 1.0f);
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
  main_out tint_symbol_3 = main_out(x_GLF_color);
  return tint_symbol_3;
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


