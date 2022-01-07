vk-gl-cts/graphicsfuzz/vector-values-multiplied-by-fragcoord/0-opt.wgsl:68:3 warning: code is unreachable
  return 0.0;
  ^^^^^^

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

float func_() {
  bool alwaysFalse = false;
  vec4 value = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec2 a = vec2(0.0f, 0.0f);
  int i = 0;
  bool x_121 = false;
  bool x_122_phi = false;
  float x_71 = tint_symbol.x;
  alwaysFalse = (x_71 < -1.0f);
  if (alwaysFalse) {
    vec2 x_76 = a;
    vec4 x_77 = value;
    value = vec4(x_76.x, x_76.y, x_77.z, x_77.w);
  }
  if (!(alwaysFalse)) {
    vec2 x_84 = x_10.injectionSwitch;
    vec4 x_85 = value;
    value = vec4(x_84.x, x_84.y, x_85.z, x_85.w);
  }
  vec4 x_87 = tint_symbol;
  vec4 x_89 = value;
  vec4 x_93 = value;
  vec2 x_95 = (((vec2(x_87.x, x_87.y) * vec2(x_89.x, x_89.y)) * vec2(2.0f, 2.0f)) + vec2(x_93.x, x_93.y));
  vec4 x_96 = value;
  value = vec4(x_96.x, x_96.y, x_95.x, x_95.y);
  i = 0;
  while (true) {
    int x_102 = i;
    float x_104 = x_10.injectionSwitch.y;
    if ((x_102 < (int(x_104) + 1))) {
    } else {
      break;
    }
    value.x = float(i);
    {
      i = (i + 1);
    }
  }
  float x_115 = value.x;
  bool x_116 = (x_115 == 1.0f);
  x_122_phi = x_116;
  if (x_116) {
    float x_120 = value.y;
    x_121 = (x_120 == 1.0f);
    x_122_phi = x_121;
  }
  if (x_122_phi) {
    return 1.0f;
  } else {
    return 0.0f;
  }
  return 0.0f;
}

void main_1() {
  int count = 0;
  int i_1 = 0;
  count = 0;
  i_1 = 0;
  while (true) {
    int x_51 = i_1;
    float x_53 = x_10.injectionSwitch.y;
    if ((x_51 < (int(x_53) + 1))) {
    } else {
      break;
    }
    float x_58 = func_();
    count = (count + int(x_58));
    {
      i_1 = (i_1 + 1);
    }
  }
  if ((count == 2)) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 1.0f);
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_4 {
  vec4 tint_symbol_2;
};
struct tint_symbol_5 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_1_inner(vec4 tint_symbol_2) {
  tint_symbol = tint_symbol_2;
  main_1();
  main_out tint_symbol_6 = main_out(x_GLF_color);
  return tint_symbol_6;
}

tint_symbol_5 tint_symbol_1(tint_symbol_4 tint_symbol_3) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_3.tint_symbol_2);
  tint_symbol_5 wrapper_result = tint_symbol_5(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_4 inputs;
  inputs.tint_symbol_2 = gl_FragCoord;
  tint_symbol_5 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


