SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

uniform buf0 x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec2 v = vec2(0.0f, 0.0f);
  float floats[9] = float[9](0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  int one = 0;
  int i = 0;
  bool alwaysFalse = false;
  v = vec2(0.0f, 0.0f);
  floats[1] = 0.0f;
  float x_46 = x_9.injectionSwitch.y;
  one = int(x_46);
  while (true) {
    i = 0;
    {
      for(; (i < one); i = (i + 1)) {
        if ((i == 0)) {
          float x_65 = x_9.injectionSwitch.x;
          float x_67 = x_9.injectionSwitch.y;
          alwaysFalse = (x_65 > x_67);
          if (!(alwaysFalse)) {
            floats[one] = 1.0f;
            x_GLF_color = vec4(1.0f, 1.0f, 0.0f, 1.0f);
          }
          v[one] = 1.0f;
          if (alwaysFalse) {
            discard;
          }
          float x_81 = x_9.injectionSwitch.y;
          if ((x_81 < 0.0f)) {
            x_GLF_color = vec4(0.0f, 1.0f, 0.0f, 1.0f);
          }
        }
      }
    }
    {
      if ((one < 0)) {
      } else {
        break;
      }
    }
  }
  bool x_102 = false;
  bool x_103_phi = false;
  float x_90 = tint_symbol.y;
  if ((x_90 >= 0.0f)) {
    float x_96 = v.y;
    bool x_97 = (x_96 == 1.0f);
    x_103_phi = x_97;
    if (x_97) {
      float x_101 = floats[1];
      x_102 = (x_101 == 1.0f);
      x_103_phi = x_102;
    }
    if (x_103_phi) {
      x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
    }
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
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
ERROR: 0:83: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:83: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



