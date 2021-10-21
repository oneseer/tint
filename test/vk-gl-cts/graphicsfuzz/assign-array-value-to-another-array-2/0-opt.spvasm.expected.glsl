SKIP: FAILED

#version 310 es
precision mediump float;

int data[9] = int[9](0, 0, 0, 0, 0, 0, 0, 0, 0);
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
int temp[7] = int[7](0, 0, 0, 0, 0, 0, 0);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

float func_i1_(inout int a) {
  int b = 0;
  int i = 0;
  bool x_115 = false;
  bool x_116_phi = false;
  b = 0;
  data[0] = 5;
  data[2] = 0;
  data[4] = 0;
  data[6] = 0;
  data[8] = 0;
  float x_71 = tint_symbol.x;
  if ((x_71 >= 0.0f)) {
    while (true) {
      int x_79 = b;
      int x_80 = a;
      if ((x_79 <= x_80)) {
      } else {
        break;
      }
      if ((b <= 5)) {
        int x_87 = b;
        int x_90 = data[b];
        temp[x_87] = x_90;
        b = (b + 2);
      }
    }
  }
  i = 0;
  {
    for(; (i < 3); i = (i + 1)) {
      int x_101 = i;
      int x_103 = temp[0];
      data[x_101] = (x_103 + 1);
    }
  }
  int x_109 = temp[0];
  bool x_110 = (x_109 == 5);
  x_116_phi = x_110;
  if (x_110) {
    int x_114 = data[0];
    x_115 = (x_114 == 6);
    x_116_phi = x_115;
  }
  if (x_116_phi) {
    return 1.0f;
  } else {
    return 0.0f;
  }
  return 0.0f;
}

void main_1() {
  int i_1 = 0;
  int param = 0;
  int param_1 = 0;
  i_1 = 0;
  {
    for(; (i_1 < 6); i_1 = (i_1 + 1)) {
      param = i_1;
      float x_55 = func_i1_(param);
      param_1 = i_1;
      float x_57 = func_i1_(param_1);
      if ((x_57 == 1.0f)) {
        x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
      } else {
        x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
      }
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
ERROR: 0:92: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:92: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



