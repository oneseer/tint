SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
float array0[3] = float[3](0.0f, 0.0f, 0.0f);
float array1[3] = float[3](0.0f, 0.0f, 0.0f);
uniform buf0 x_11;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int q = 0;
  int i = 0;
  int c = 0;
  q = 0;
  float x_55 = tint_symbol.x;
  i = (int(x_55) % 3);
  c = 0;
  {
    for(; (c < 3); c = (c + 1)) {
      array0[c] = 0.0f;
      array1[c] = 0.0f;
      float x_65 = x_11.injectionSwitch.x;
      switch((int(x_65) + q)) {
        case 51: {
          while (true) {
            if (true) {
            } else {
              break;
            }
          }
          array0[c] = 1.0f;
          /* fallthrough */
        }
        case 61: {
          array1[0] = 1.0f;
          array1[c] = 1.0f;
          break;
        }
        case 0: {
          q = 61;
          break;
        }
        default: {
          break;
        }
      }
    }
  }
  float x_79 = array1[i];
  float x_81 = array0[i];
  float x_83 = array0[i];
  x_GLF_color = vec4(x_79, x_81, x_83, 1.0f);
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
ERROR: 0:70: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:70: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



