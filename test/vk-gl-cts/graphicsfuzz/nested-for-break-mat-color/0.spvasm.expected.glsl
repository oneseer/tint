SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  float one;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_7;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  mat4 m44 = mat4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  int x_10_phi = 0;
  m44 = mat4(vec4(1.0f, 2.0f, 3.0f, 4.0f), vec4(5.0f, 6.0f, 7.0f, 8.0f), vec4(9.0f, 10.0f, 11.0f, 12.0f), vec4(13.0f, 14.0f, 15.0f, 16.0f));
  x_10_phi = 0;
  while (true) {
    int x_9 = 0;
    int x_11_phi = 0;
    int x_10 = x_10_phi;
    if ((x_10 < 4)) {
    } else {
      break;
    }
    float x_63 = tint_symbol.y;
    if ((x_63 < 0.0f)) {
      break;
    }
    x_11_phi = 0;
    while (true) {
      int x_8 = 0;
      int x_11 = x_11_phi;
      if ((x_11 < 4)) {
      } else {
        break;
      }
      {
        float x_72 = x_7.one;
        int x_73_save = x_10;
        int x_73_save_1 = x_11;
        float x_74 = m44[x_73_save][x_73_save_1];
        m44[x_73_save][x_73_save_1] = (x_74 + x_72);
        x_8 = (x_11 + 1);
        x_11_phi = x_8;
      }
    }
    {
      x_9 = (x_10 + 1);
      x_10_phi = x_9;
    }
  }
  float x_77 = m44[1].y;
  vec4 x_79_1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  x_79_1.x = (x_77 - 6.0f);
  vec4 x_79 = x_79_1;
  float x_81 = m44[2].z;
  vec4 x_83_1 = x_79;
  x_83_1.w = (x_81 - 11.0f);
  x_GLF_color = x_83_1;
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
ERROR: 0:73: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:73: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



