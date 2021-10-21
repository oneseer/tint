SKIP: FAILED

#version 310 es
precision mediump float;

struct S {
  int f0;
  mat4x3 f1;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int x_51 = 0;
  int x_12_phi = 0;
  while (true) {
    S x_45 = S(0, mat4x3(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f));
    S x_45_phi = S(0, mat4x3(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f));
    int x_11_phi = 0;
    S tint_symbol_5 = S(0, mat4x3(vec3(1.0f, 0.0f, 0.0f), vec3(0.0f, 1.0f, 0.0f), vec3(0.0f, 0.0f, 1.0f), vec3(0.0f, 0.0f, 0.0f)));
    x_45_phi = tint_symbol_5;
    x_11_phi = 0;
    while (true) {
      S x_46 = S(0, mat4x3(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f));
      int x_9 = 0;
      x_45 = x_45_phi;
      int x_11 = x_11_phi;
      float x_49 = tint_symbol.x;
      x_51 = ((x_49 == 0.0f) ? 1 : 2);
      if ((x_11 < x_51)) {
      } else {
        break;
      }
      {
        x_GLF_color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
        x_46 = x_45;
        x_46.f0 = (x_45.f0 + 1);
        x_9 = (x_11 + 1);
        x_45_phi = x_46;
        x_11_phi = x_9;
      }
    }
    if ((x_45.f0 < 1000)) {
      break;
    }
    break;
  }
  x_12_phi = 0;
  while (true) {
    int x_6 = 0;
    int x_12 = x_12_phi;
    if ((x_12 < x_51)) {
    } else {
      break;
    }
    {
      x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
      x_6 = (x_12 + 1);
      x_12_phi = x_6;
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
  main_out tint_symbol_6 = main_out(x_GLF_color);
  return tint_symbol_6;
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
ERROR: 0:74: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:74: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



