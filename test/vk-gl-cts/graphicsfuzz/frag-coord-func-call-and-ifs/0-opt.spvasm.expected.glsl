SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

uniform buf0 x_9;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float x_43 = 0.0f;
  float x_44 = 0.0f;
  float x_45 = 0.0f;
  int x_46 = 0;
  int zero = 0;
  vec2 param = vec2(0.0f, 0.0f);
  vec2 temp = vec2(0.0f, 0.0f);
  vec4 x_47 = tint_symbol;
  param = vec2(x_47.x, x_47.y);
  while (true) {
    float x_54 = param.y;
    if ((x_54 < 50.0f)) {
      float x_60 = x_9.injectionSwitch.y;
      x_44 = x_60;
    } else {
      x_44 = 0.0f;
    }
    float x_61 = x_44;
    x_43 = x_61;
    float x_63 = tint_symbol.y;
    float x_65 = ((x_63 < 50.0f) ? 1.0f : 0.0f);
    x_45 = x_65;
    if (((x_61 - x_65) < 1.0f)) {
      x_46 = 0;
      break;
    }
    x_46 = 1;
    break;
    {
      if (false) {
      } else {
        break;
      }
    }
  }
  int x_70 = x_46;
  zero = x_70;
  if ((x_70 == 1)) {
    return;
  }
  x_GLF_color = vec4(0.0f, 1.0f, 1.0f, 1.0f);
  float x_75 = tint_symbol.x;
  float x_77 = x_9.injectionSwitch.x;
  if ((x_75 >= x_77)) {
    float x_82 = tint_symbol.y;
    if ((x_82 >= 0.0f)) {
      float x_87 = x_9.injectionSwitch.y;
      x_GLF_color.x = x_87;
    }
  }
  float x_90 = tint_symbol.y;
  if ((x_90 >= 0.0f)) {
    float x_95 = x_9.injectionSwitch.x;
    x_GLF_color.y = x_95;
  }
  vec4 x_97 = tint_symbol;
  vec2 x_98 = vec2(x_97.x, x_97.y);
  vec2 x_101 = vec2(x_98.x, x_98.y);
  temp = x_101;
  if ((x_101.y >= 0.0f)) {
    float x_107 = x_9.injectionSwitch.x;
    x_GLF_color.z = x_107;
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
ERROR: 0:89: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:89: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



