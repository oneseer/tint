SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

float func_() {
  int x = 0;
  float x_99 = tint_symbol.x;
  if ((x_99 < 1.0f)) {
    return 5.0f;
  }
  float x_104 = x_7.injectionSwitch.x;
  float x_106 = x_7.injectionSwitch.y;
  if ((x_104 > x_106)) {
    return 1.0f;
  }
  float x_111 = x_7.injectionSwitch.x;
  x = int(x_111);
  float x_114 = x_7.injectionSwitch.x;
  x = (x + (int(clamp(x_114, 0.0f, 1.0f)) * 3));
  return (5.0f + float(x));
}

void main_1() {
  int i = 0;
  int j = 0;
  vec2 data[17] = vec2[17](vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f), vec2(0.0f, 0.0f));
  i = 0;
  while (true) {
    int x_48 = i;
    float x_50 = x_7.injectionSwitch.x;
    if ((x_48 < (4 + int(x_50)))) {
    } else {
      break;
    }
    float x_56 = tint_symbol.x;
    if ((x_56 >= 0.0f)) {
      j = 0;
      while (true) {
        bool x_81 = false;
        bool x_82_phi = false;
        if ((j < 4)) {
        } else {
          break;
        }
        int x_67 = j;
        int x_69 = i;
        float x_71 = func_();
        data[((4 * x_67) + x_69)].x = x_71;
        float x_74 = data[0].x;
        bool x_75 = (x_74 == 5.0f);
        x_82_phi = x_75;
        if (!(x_75)) {
          float x_80 = data[15].x;
          x_81 = (x_80 == 5.0f);
          x_82_phi = x_81;
        }
        if (x_82_phi) {
          x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
        } else {
          x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        }
        float x_87 = x_7.injectionSwitch.x;
        float x_89 = x_7.injectionSwitch.y;
        if ((x_87 > x_89)) {
          return;
        }
        {
          j = (j + 1);
        }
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
struct tint_symbol_3 {
  vec4 gl_FragCoord_param;
};
struct tint_symbol_4 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_1_inner(vec4 gl_FragCoord_param) {
  tint_symbol = gl_FragCoord_param;
  main_1();
  main_out tint_symbol_5 = main_out(x_GLF_color);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.gl_FragCoord_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_3 inputs;
  inputs.gl_FragCoord_param = gl_Position;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


Error parsing GLSL shader:
ERROR: 0:96: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:96: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



