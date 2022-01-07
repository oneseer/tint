#version 310 es
precision mediump float;

struct buf0 {
  float one;
};

layout (binding = 0) uniform buf0_1 {
  float one;
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 v = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 res = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  v = vec4(8.399999619f, -864.664978027f, 945.41998291f, 1.0f);
  float x_31 = x_7.one;
  res = (mat4(vec4(x_31, 0.0f, 0.0f, 0.0f), vec4(0.0f, x_31, 0.0f, 0.0f), vec4(0.0f, 0.0f, x_31, 0.0f), vec4(0.0f, 0.0f, 0.0f, x_31)) * v);
  if ((distance(v, res) < 0.01f)) {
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


