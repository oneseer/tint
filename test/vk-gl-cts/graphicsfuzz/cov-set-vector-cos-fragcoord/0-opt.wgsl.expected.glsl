SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  float one;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec2 a = vec2(0.0f, 0.0f);
  vec3 b = vec3(0.0f, 0.0f, 0.0f);
  bool x_105 = false;
  bool x_111 = false;
  bool x_106_phi = false;
  bool x_112_phi = false;
  a = vec2(1.0f, 1.0f);
  b = vec3(0.0f, 0.0f, 0.0f);
  float x_52 = tint_symbol.y;
  if ((int(x_52) < 40)) {
    b = vec3(0.100000001f, 0.100000001f, 0.100000001f);
  } else {
    float x_59 = tint_symbol.y;
    if ((int(x_59) < 60)) {
      b = vec3(0.200000003f, 0.200000003f, 0.200000003f);
    } else {
      float x_66 = tint_symbol.y;
      if ((x_66 < 80.0f)) {
        float x_72 = a.x;
        float x_74 = x_8.one;
        b = (cos((vec3(x_72, x_72, x_72) + vec3(x_74, x_74, x_74))) + vec3(0.01f, 0.01f, 0.01f));
      } else {
        float x_82 = tint_symbol.y;
        if ((int(x_82) < 100)) {
          float x_89 = x_8.one;
          b = cos(vec3(x_89, x_89, x_89));
        } else {
          float x_93 = tint_symbol.y;
          if ((int(x_93) < 500)) {
            b = vec3(0.540302277f, 0.540302277f, -0.99996084f);
          }
        }
      }
    }
  }
  float x_99 = b.x;
  bool x_100 = (x_99 < 1.019999981f);
  x_106_phi = x_100;
  if (x_100) {
    float x_104 = b.y;
    x_105 = (x_104 < 1.019999981f);
    x_106_phi = x_105;
  }
  bool x_106 = x_106_phi;
  x_112_phi = x_106;
  if (x_106) {
    float x_110 = b.z;
    x_111 = (x_110 < 1.019999981f);
    x_112_phi = x_111;
  }
  if (x_112_phi) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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
ERROR: 0:81: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:81: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



