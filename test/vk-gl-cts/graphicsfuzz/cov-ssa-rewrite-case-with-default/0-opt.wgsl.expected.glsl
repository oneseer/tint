vk-gl-cts/graphicsfuzz/cov-ssa-rewrite-case-with-default/0-opt.wgsl:16:3 warning: code is unreachable
  return vec4<f32>(0.0, 0.0, 0.0, 0.0);
  ^^^^^^

#version 310 es
precision mediump float;

struct buf0 {
  int one;
};

layout (binding = 0) uniform buf0_1 {
  int one;
} x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

vec4 func_() {
  int x_48 = x_6.one;
  if ((x_48 == 1)) {
    return vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    return vec4(0.0f, 0.0f, 0.0f, 0.0f);
  }
  return vec4(0.0f, 0.0f, 0.0f, 0.0f);
}

void main_1() {
  int i = 0;
  x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  i = 0;
  while (true) {
    int x_33 = i;
    int x_35 = x_6.one;
    if ((x_33 <= x_35)) {
    } else {
      break;
    }
    switch(i) {
      case 1: {
        vec4 x_43 = func_();
        x_GLF_color = x_43;
        /* fallthrough */
      }
      default: {
        /* fallthrough */
      }
      case 0: {
        x_GLF_color.y = 0.0f;
        break;
      }
    }
    {
      i = (i + 1);
    }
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


