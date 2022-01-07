#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  bool x_36 = false;
  vec3 x_37 = vec3(0.0f, 0.0f, 0.0f);
  int x_6 = 0;
  vec3 x_38 = vec3(0.0f, 0.0f, 0.0f);
  vec3 x_51 = vec3(0.0f, 0.0f, 0.0f);
  vec3 x_54 = vec3(0.0f, 0.0f, 0.0f);
  bool x_40_phi = false;
  vec3 x_55_phi = vec3(0.0f, 0.0f, 0.0f);
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  x_36 = false;
  x_40_phi = false;
  while (true) {
    bool x_45 = false;
    bool x_45_phi = false;
    int x_7_phi = 0;
    vec3 x_51_phi = vec3(0.0f, 0.0f, 0.0f);
    bool x_52_phi = false;
    bool x_40 = x_40_phi;
    x_6 = 0;
    x_45_phi = x_40;
    x_7_phi = 0;
    while (true) {
      x_45 = x_45_phi;
      int x_7 = x_7_phi;
      x_51_phi = vec3(0.0f, 0.0f, 0.0f);
      x_52_phi = x_45;
      if ((x_7 < 0)) {
      } else {
        break;
      }
      x_36 = true;
      x_37 = vec3(1.0f, 1.0f, 1.0f);
      x_51_phi = vec3(1.0f, 1.0f, 1.0f);
      x_52_phi = true;
      break;
      {
        x_45_phi = false;
        x_7_phi = 0;
      }
    }
    x_51 = x_51_phi;
    bool x_52 = x_52_phi;
    x_55_phi = x_51;
    if (x_52) {
      break;
    }
    x_54 = vec3(0.0f, 0.0f, 0.0f);
    x_36 = true;
    x_55_phi = x_54;
    break;
    {
      x_40_phi = false;
    }
  }
  x_38 = x_55_phi;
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


