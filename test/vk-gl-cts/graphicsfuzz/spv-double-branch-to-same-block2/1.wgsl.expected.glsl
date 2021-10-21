SKIP: FAILED

#version 310 es
precision mediump float;

struct buf1 {
  vec2 resolution;
};
struct buf0 {
  vec2 injectionSwitch;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_6;
uniform buf0 x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  float data[10] = float[10](0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  int x_41_phi = 0;
  int x_53_phi = 0;
  x_41_phi = 0;
  while (true) {
    int x_42 = 0;
    int x_41 = x_41_phi;
    if ((x_41 < 10)) {
    } else {
      break;
    }
    {
      float x_49 = x_9.injectionSwitch.y;
      data[x_41] = (float((10 - x_41)) * x_49);
      x_42 = (x_41 + 1);
      x_41_phi = x_42;
    }
  }
  x_53_phi = 0;
  while (true) {
    int x_54 = 0;
    int x_60_phi = 0;
    int x_53 = x_53_phi;
    if ((x_53 < 9)) {
    } else {
      break;
    }
    x_60_phi = 0;
    while (true) {
      bool x_83 = false;
      bool x_84 = false;
      int x_61 = 0;
      bool x_85_phi = false;
      int x_60 = x_60_phi;
      if ((x_60 < 10)) {
      } else {
        break;
      }
      if ((x_60 < (x_53 + 1))) {
        {
          x_61 = (x_60 + 1);
          x_60_phi = x_61;
        }
        continue;
      }
      int x_70_save = x_53;
      float x_71 = data[x_70_save];
      int x_72_save = x_60;
      float x_73 = data[x_72_save];
      float x_75 = tint_symbol.y;
      float x_77 = x_6.resolution.y;
      if ((x_75 < (x_77 * 0.5f))) {
        x_83 = (x_71 > x_73);
        x_85_phi = x_83;
      } else {
        x_84 = (x_71 < x_73);
        x_85_phi = x_84;
      }
      if (x_85_phi) {
        float x_88 = data[x_70_save];
        float x_89 = data[x_72_save];
        data[x_70_save] = x_89;
        data[x_72_save] = x_88;
      }
      {
        x_61 = (x_60 + 1);
        x_60_phi = x_61;
      }
    }
    {
      x_54 = (x_53 + 1);
      x_53_phi = x_54;
    }
  }
  float x_91 = tint_symbol.x;
  float x_93 = x_6.resolution.x;
  if ((x_91 < (x_93 * 0.5f))) {
    float x_100 = data[0];
    float x_103 = data[5];
    float x_106 = data[9];
    x_GLF_color = vec4((x_100 * 0.100000001f), (x_103 * 0.100000001f), (x_106 * 0.100000001f), 1.0f);
  } else {
    float x_110 = data[5];
    float x_113 = data[9];
    float x_116 = data[0];
    x_GLF_color = vec4((x_110 * 0.100000001f), (x_113 * 0.100000001f), (x_116 * 0.100000001f), 1.0f);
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
ERROR: 0:117: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:117: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



