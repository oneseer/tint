#version 310 es
precision mediump float;

struct buf0 {
  float fourtytwo;
};

layout (binding = 0) uniform buf0_1 {
  float fourtytwo;
} x_5;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  bool x_36 = false;
  bool x_37_phi = false;
  float x_23 = x_5.fourtytwo;
  float x_25 = x_5.fourtytwo;
  bool x_27 = (clamp(1.0f, x_23, x_25) > 42.0f);
  x_37_phi = x_27;
  if (!(x_27)) {
    float x_32 = x_5.fourtytwo;
    float x_34 = x_5.fourtytwo;
    x_36 = (clamp(1.0f, x_32, x_34) < 42.0f);
    x_37_phi = x_36;
  }
  if (x_37_phi) {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  } else {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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


