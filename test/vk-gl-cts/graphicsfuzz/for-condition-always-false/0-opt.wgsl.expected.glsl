#version 310 es
precision mediump float;

vec4 color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

vec3 drawShape_vf2_(inout vec2 pos) {
  bool c3 = false;
  bool x_35_phi = false;
  float x_32 = pos.y;
  bool x_33 = (x_32 < 1.0f);
  c3 = x_33;
  x_35_phi = x_33;
  {
    for(; x_35_phi; x_35_phi = false) {
      return vec3(1.0f, 1.0f, 1.0f);
    }
  }
  return vec3(1.0f, 1.0f, 1.0f);
}

void main_1() {
  vec2 param = vec2(0.0f, 0.0f);
  param = vec2(1.0f, 1.0f);
  vec3 x_29 = drawShape_vf2_(param);
  color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  return;
}

struct main_out {
  vec4 color_1;
};
struct tint_symbol_1 {
  vec4 color_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_2 = main_out(color);
  return tint_symbol_2;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.color_1 = inner_result.color_1;
  return wrapper_result;
}
out vec4 color_1;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  color_1 = outputs.color_1;
}


