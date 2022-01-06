#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 GLF_live15c = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int GLF_live15i = 0;
  vec4 GLF_live15d = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int GLF_live15i_1 = 0;
  GLF_live15c = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  GLF_live15i = 0;
  {
    for(; (GLF_live15i < 4); GLF_live15i = (GLF_live15i + 1)) {
      if ((GLF_live15i >= 3)) {
        break;
      }
      float x_49 = GLF_live15c.y;
      if ((x_49 >= 1.0f)) {
        GLF_live15c[GLF_live15i] = 1.0f;
      }
    }
  }
  GLF_live15d = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  GLF_live15i_1 = 0;
  {
    for(; (GLF_live15i_1 < 4); GLF_live15i_1 = (GLF_live15i_1 + 1)) {
      if ((GLF_live15i_1 >= 3)) {
        break;
      }
      float x_64 = GLF_live15d.y;
      if ((x_64 >= 1.0f)) {
        GLF_live15d[GLF_live15i_1] = 1.0f;
      }
    }
  }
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


