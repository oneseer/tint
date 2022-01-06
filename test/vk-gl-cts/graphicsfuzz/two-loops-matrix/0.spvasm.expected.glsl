#version 310 es
precision mediump float;

struct buf0 {
  mat4 matrix_a_uni;
};

layout (binding = 0) uniform buf0_1 {
  mat4 matrix_a_uni;
} x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int x = 0;
  vec4 matrix_u = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int b = 0;
  vec4 matrix_b = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 x_42 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  x = 4;
  {
    for(; (x >= 1); x = (x - 1)) {
      matrix_u[x] = 1.0f;
    }
  }
  b = 4;
  while (true) {
    float x_55 = x_8.matrix_a_uni[0].x;
    if ((x_55 < -1.0f)) {
    } else {
      break;
    }
    int x_14 = b;
    if ((b > 1)) {
      x_42 = min(matrix_b, matrix_b);
    } else {
      x_42 = matrix_u;
    }
    float x_67 = x_42.y;
    matrix_b[x_14] = x_67;
    {
      b = (b - 1);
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


