SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_6;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int i = 0;
  int x_31 = x_6.x_GLF_uniform_int_values[0].el;
  int x_34 = x_6.x_GLF_uniform_int_values[1].el;
  int x_37 = x_6.x_GLF_uniform_int_values[1].el;
  int x_40 = x_6.x_GLF_uniform_int_values[0].el;
  x_GLF_color = vec4(float(x_31), float(x_34), float(x_37), float(x_40));
  float x_44 = tint_symbol.y;
  if ((x_44 < 0.0f)) {
    int x_49 = x_6.x_GLF_uniform_int_values[1].el;
    float x_50 = float(x_49);
    x_GLF_color = vec4(x_50, x_50, x_50, x_50);
  }
  int x_53 = x_6.x_GLF_uniform_int_values[1].el;
  i = x_53;
  while (true) {
    int x_58 = i;
    int x_60 = x_6.x_GLF_uniform_int_values[2].el;
    if ((x_58 < x_60)) {
    } else {
      break;
    }
    float x_64 = tint_symbol.x;
    if ((x_64 > 0.0f)) {
      float x_69 = tint_symbol.y;
      if ((x_69 < 0.0f)) {
        int x_74 = x_6.x_GLF_uniform_int_values[1].el;
        float x_75 = float(x_74);
        x_GLF_color = vec4(x_75, x_75, x_75, x_75);
        break;
      }
    }
    float x_78 = tint_symbol.x;
    if ((x_78 > 0.0f)) {
      float x_83 = tint_symbol.y;
      if ((x_83 < 0.0f)) {
        int x_88 = x_6.x_GLF_uniform_int_values[1].el;
        float x_89 = float(x_88);
        x_GLF_color = vec4(x_89, x_89, x_89, x_89);
      }
    }
    {
      i = (i + 1);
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
ERROR: 0:73: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:73: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



