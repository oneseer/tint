SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

uniform buf0 x_7;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int loop_count = 0;
  loop_count = 0;
  float x_33 = x_7.injectionSwitch.x;
  float x_35 = x_7.injectionSwitch.y;
  bool x_36 = (x_33 > x_35);
  if (x_36) {
    return;
  }
  float x_40 = tint_symbol.x;
  bool x_41 = (x_40 < 0.0f);
  {
    for(; (loop_count < 100); loop_count = (loop_count + 1)) {
      if (x_36) {
        break;
      }
      if (x_36) {
        x_GLF_color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
      } else {
        if (x_41) {
          return;
        }
      }
      if (x_36) {
        x_GLF_color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
      } else {
        x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
      }
      if (x_36) {
        return;
      }
      if (x_41) {
        {
          for(; (loop_count < 100); loop_count = (loop_count + 1)) {
          }
        }
      }
    }
  }
  if ((loop_count >= 100)) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  } else {
    x_GLF_color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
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
ERROR: 0:69: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:69: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



