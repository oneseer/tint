vk-gl-cts/graphicsfuzz/cov-liveinterval-different-dest/0-opt.wgsl:35:3 warning: code is unreachable
  return vec3<f32>(0.0, 0.0, 0.0);
  ^^^^^^

#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

vec3 func_() {
  vec2 v = vec2(0.0f, 0.0f);
  int i = 0;
  int k = 0;
  v = vec2(1.0f, 1.0f);
  i = 0;
  k = 0;
  {
    for(; (k < 2); k = (k + 1)) {
      float x_83 = v.y;
      if (((x_83 + 1.0f) > 4.0f)) {
        break;
      }
      v.y = 1.0f;
      i = (i + 1);
    }
  }
  if ((i < 10)) {
    return vec3(1.0f, 0.0f, 0.0f);
  } else {
    return vec3(0.0f, 0.0f, 1.0f);
  }
  return vec3(0.0f, 0.0f, 0.0f);
}

void main_1() {
  int j = 0;
  vec3 data[2] = vec3[2](vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f));
  int j_1 = 0;
  j = 0;
  {
    for(; (j < 1); j = (j + 1)) {
      int x_49 = j;
      vec3 x_50 = func_();
      data[x_49] = x_50;
    }
  }
  j_1 = 0;
  {
    for(; (j_1 < 1); j_1 = (j_1 + 1)) {
      int x_61 = j_1;
      vec3 x_64 = func_();
      data[((4 * x_61) + 1)] = x_64;
    }
  }
  vec3 x_69 = data[0];
  x_GLF_color = vec4(x_69.x, x_69.y, x_69.z, 1.0f);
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


