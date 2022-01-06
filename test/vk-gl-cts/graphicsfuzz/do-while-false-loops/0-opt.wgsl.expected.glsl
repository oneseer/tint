vk-gl-cts/graphicsfuzz/do-while-false-loops/0-opt.wgsl:32:7 warning: code is unreachable
      return vec3<f32>(0.0, 0.0, 0.0);
      ^^^^^^

vk-gl-cts/graphicsfuzz/do-while-false-loops/0-opt.wgsl:34:5 warning: code is unreachable
    return vec3<f32>(0.0, 0.0, 0.0);
    ^^^^^^

vk-gl-cts/graphicsfuzz/do-while-false-loops/0-opt.wgsl:36:3 warning: code is unreachable
  return vec3<f32>(0.0, 0.0, 0.0);
  ^^^^^^

#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

vec3 f_() {
  int iteration = 0;
  int k = 0;
  iteration = 0;
  k = 0;
  {
    for(; (k < 100); k = (k + 1)) {
      iteration = (iteration + 1);
    }
  }
  if ((iteration < 100)) {
    return vec3(1.0f, float((iteration - 1)), float((iteration - 1)));
  } else {
    while (true) {
      while (true) {
        return vec3(1.0f, 0.0f, 0.0f);
      }
      return vec3(0.0f, 0.0f, 0.0f);
    }
    return vec3(0.0f, 0.0f, 0.0f);
  }
  return vec3(0.0f, 0.0f, 0.0f);
}

void main_1() {
  vec3 x_35 = f_();
  x_GLF_color = vec4(x_35.x, x_35.y, x_35.z, 1.0f);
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


