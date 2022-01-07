#version 310 es
precision mediump float;

struct buf0 {
  ivec4 sequence;
};

layout (binding = 0) uniform buf0_1 {
  ivec4 sequence;
} x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  ivec4 a = ivec4(0, 0, 0, 0);
  int i = 0;
  int sum = 0;
  a = ivec4(0, 0, 0, 0);
  i = 0;
  while (true) {
    int x_40 = i;
    int x_42 = x_7.sequence.w;
    if ((x_40 < (x_42 + 1))) {
    } else {
      break;
    }
    int x_46 = i;
    int x_48 = x_7.sequence.x;
    int x_52 = x_7.sequence[clamp(x_46, x_48, i)];
    if ((x_52 == 1)) {
      a[i] = 5;
    } else {
      a[i] = i;
    }
    {
      i = (i + 1);
    }
  }
  int x_65 = a.x;
  int x_67 = a.y;
  int x_70 = a.z;
  int x_73 = a.w;
  sum = (((x_65 + x_67) + x_70) + x_73);
  if ((sum == 10)) {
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


