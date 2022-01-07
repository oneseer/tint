#version 310 es
precision mediump float;

struct buf0 {
  float one;
};

layout (binding = 0) uniform buf0_1 {
  float one;
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float f = 0.0f;
  int a = 0;
  int b = 0;
  int c = 0;
  int i = 0;
  vec3 v = vec3(0.0f, 0.0f, 0.0f);
  float x_42 = x_6.one;
  f = x_42;
  a = 1;
  b = 0;
  c = 1;
  i = 0;
  {
    for(; (i < 3); i = (i + 1)) {
      v[i] = (f + float(i));
    }
  }
  float x_59 = x_6.one;
  if ((x_59 == 1.0f)) {
    while (true) {
      x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
      {
        if (((c & (a | b)) == 0)) {
        } else {
          break;
        }
      }
    }
    float x_74 = x_6.one;
    if ((x_74 == 1.0f)) {
      x_GLF_color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
    }
  }
  float x_79 = v.x;
  float x_83 = v.y;
  float x_87 = v.z;
  vec3 x_90 = vec3(((x_79 == 1.0f) ? 1.0f : 0.0f), ((x_83 == 2.0f) ? 0.0f : 1.0f), ((x_87 == 3.0f) ? 0.0f : 1.0f));
  x_GLF_color = vec4(x_90.x, x_90.y, x_90.z, x_GLF_color.w);
  x_GLF_color.w = 1.0f;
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


