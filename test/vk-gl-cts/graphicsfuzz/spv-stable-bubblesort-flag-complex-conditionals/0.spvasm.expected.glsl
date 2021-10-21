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
uniform buf1 x_9;
uniform buf0 x_13;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

bool checkSwap_f1_f1_(inout float a, inout float b) {
  bool x_144 = false;
  float x_146 = tint_symbol.y;
  float x_148 = x_9.resolution.y;
  if ((x_146 < (x_148 / 2.0f))) {
    float x_154 = a;
    float x_155 = b;
    x_144 = (x_154 > x_155);
  } else {
    float x_157 = a;
    float x_158 = b;
    x_144 = (x_157 < x_158);
  }
  return x_144;
}

void main_1() {
  int i = 0;
  float data[10] = float[10](0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  int i_1 = 0;
  int j = 0;
  bool doSwap = false;
  float param = 0.0f;
  float param_1 = 0.0f;
  float temp = 0.0f;
  i = 0;
  {
    for(; (i < 10); i = (i + 1)) {
      int x_59 = i;
      int x_60 = i;
      float x_64 = x_13.injectionSwitch.y;
      data[x_59] = (float((10 - x_60)) * x_64);
    }
  }
  i_1 = 0;
  {
    for(; (i_1 < 9); i_1 = (i_1 + 1)) {
      j = 0;
      {
        for(; (j < 10); j = (j + 1)) {
          if ((j < (i_1 + 1))) {
            continue;
          }
          int x_90 = j;
          float x_92 = data[i_1];
          param = x_92;
          float x_94 = data[x_90];
          param_1 = x_94;
          bool x_95 = checkSwap_f1_f1_(param, param_1);
          doSwap = x_95;
          if (doSwap) {
            float x_101 = data[i_1];
            temp = x_101;
            int x_102 = i_1;
            float x_105 = data[j];
            data[x_102] = x_105;
            data[j] = temp;
          }
        }
      }
    }
  }
  float x_115 = tint_symbol.x;
  float x_117 = x_9.resolution.x;
  if ((x_115 < (x_117 / 2.0f))) {
    float x_124 = data[0];
    float x_127 = data[5];
    float x_130 = data[9];
    x_GLF_color = vec4((x_124 / 10.0f), (x_127 / 10.0f), (x_130 / 10.0f), 1.0f);
  } else {
    float x_134 = data[5];
    float x_137 = data[9];
    float x_140 = data[0];
    x_GLF_color = vec4((x_134 / 10.0f), (x_137 / 10.0f), (x_140 / 10.0f), 1.0f);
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
ERROR: 0:104: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:104: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



