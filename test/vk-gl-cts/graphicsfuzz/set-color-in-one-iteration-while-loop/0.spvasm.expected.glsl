SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 injectionSwitch;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_6;

void main_1() {
  while (true) {
    vec4 x_42 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    bool x_39 = false;
    bool x_38_phi = false;
    vec4 x_41_phi = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    float x_32 = tint_symbol.x;
    int x_34 = int(clamp(x_32, 0.0f, 1.0f));
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    x_38_phi = false;
    x_41_phi = vec4(0.0f, 0.0f, 0.0f, 0.0f);
    while (true) {
      vec4 x_42_phi = vec4(0.0f, 0.0f, 0.0f, 0.0f);
      int x_47_phi = 0;
      bool x_39_phi = false;
      bool x_38 = x_38_phi;
      x_42_phi = x_41_phi;
      x_47_phi = 0;
      while (true) {
        vec4 x_45 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        int x_48 = 0;
        x_42 = x_42_phi;
        int x_47 = x_47_phi;
        float x_50 = x_6.injectionSwitch.y;
        x_39_phi = x_38;
        if ((x_47 < (x_34 + int(x_50)))) {
        } else {
          break;
        }
        vec4 x_66 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        vec4 x_70 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        vec4 x_45_phi = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        if ((x_34 < 0)) {
          x_39_phi = true;
          break;
        } else {
          if ((x_34 == 1)) {
            float x_64 = float(x_34);
            vec2 x_65 = vec2(x_64, x_64);
            x_66 = vec4(x_65.x, x_42.y, x_42.z, x_65.y);
            x_45_phi = x_66;
          } else {
            float x_68 = float((x_34 + 1));
            vec2 x_69 = vec2(x_68, x_68);
            x_70 = vec4(x_69.x, x_42.y, x_42.z, x_69.y);
            x_45_phi = x_70;
          }
          x_45 = x_45_phi;
        }
        {
          x_48 = (x_47 + 1);
          x_42_phi = x_45;
          x_47_phi = x_48;
        }
      }
      x_39 = x_39_phi;
      if (x_39) {
        break;
      }
      {
        x_38_phi = x_39;
        x_41_phi = x_42;
        if ((x_34 < 0)) {
        } else {
          break;
        }
      }
    }
    if (x_39) {
      break;
    }
    x_GLF_color = x_42;
    break;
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
ERROR: 0:99: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:99: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



