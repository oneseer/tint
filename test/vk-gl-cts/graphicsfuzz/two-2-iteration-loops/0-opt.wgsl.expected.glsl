SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_8;

void main_1() {
  int odd_index = 0;
  int even_index = 0;
  int j = 0;
  int ll = 0;
  bool x_59 = false;
  bool x_60_phi = false;
  x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  float x_53 = tint_symbol.x;
  bool x_54 = (x_53 < 128.0f);
  x_60_phi = x_54;
  if (x_54) {
    float x_58 = tint_symbol.y;
    x_59 = (x_58 < 128.0f);
    x_60_phi = x_59;
  }
  if (x_60_phi) {
    return;
  }
  odd_index = 0;
  while (true) {
    if ((odd_index <= 1)) {
    } else {
      break;
    }
    float x_70 = x_GLF_color.x;
    x_GLF_color.x = (x_70 + 0.25f);
    odd_index = (odd_index + 1);
  }
  even_index = 1;
  while (true) {
    if ((even_index >= 0)) {
    } else {
      break;
    }
    float x_80 = x_GLF_color.x;
    x_GLF_color.x = (x_80 + 0.25f);
    float x_84 = x_8.injectionSwitch.x;
    float x_86 = x_8.injectionSwitch.y;
    if ((x_84 > x_86)) {
      continue;
    }
    if ((even_index >= 1)) {
      discard;
    }
    j = 1;
    {
      for(; true; j = (j + 1)) {
        if ((ll >= 3)) {
          break;
        }
        ll = (ll + 1);
        if ((asuint(j) < 1u)) {
          continue;
        }
        float x_106 = x_8.injectionSwitch.x;
        float x_108 = x_8.injectionSwitch.y;
        if ((x_106 > x_108)) {
          break;
        }
      }
    }
    float x_113 = x_8.injectionSwitch.x;
    float x_115 = x_8.injectionSwitch.y;
    if ((x_113 > x_115)) {
      x_GLF_color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
    }
    even_index = (even_index - 1);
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
ERROR: 0:64: 'asuint' : no matching overloaded function found 
ERROR: 0:64: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



