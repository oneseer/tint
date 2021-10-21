SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  int five;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_10;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

float func_f1_(inout float x) {
  float x_56 = x;
  if ((x_56 > 5.0f)) {
    float x_61 = tint_symbol.x;
    if ((x_61 < 0.5f)) {
      discard;
    } else {
      float x_67 = tint_symbol.y;
      if ((x_67 < 0.5f)) {
        discard;
      }
    }
  }
  float x_71 = x;
  return (x_71 + 1.0f);
}

void main_1() {
  float f = 0.0f;
  int i = 0;
  float param = 0.0f;
  f = 0.0f;
  i = 0;
  while (true) {
    int x_39 = i;
    int x_41 = x_10.five;
    if ((x_39 < x_41)) {
    } else {
      break;
    }
    {
      param = float(i);
      float x_47 = func_f1_(param);
      f = x_47;
      i = (i + 1);
    }
  }
  if ((f == 5.0f)) {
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
ERROR: 0:67: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:67: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



