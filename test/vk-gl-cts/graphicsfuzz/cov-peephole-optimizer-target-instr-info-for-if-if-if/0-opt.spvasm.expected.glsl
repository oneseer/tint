SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[2];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_6;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_9;

void main_1() {
  int i = 0;
  int x_37 = x_6.x_GLF_uniform_int_values[1].el;
  float x_38 = float(x_37);
  x_GLF_color = vec4(x_38, x_38, x_38, x_38);
  int x_41 = x_6.x_GLF_uniform_int_values[1].el;
  i = x_41;
  while (true) {
    int x_46 = i;
    int x_48 = x_6.x_GLF_uniform_int_values[2].el;
    if ((x_46 < x_48)) {
    } else {
      break;
    }
    float x_52 = tint_symbol.y;
    float x_54 = x_9.x_GLF_uniform_float_values[0].el;
    if ((x_52 < x_54)) {
      float x_59 = tint_symbol.x;
      float x_61 = x_9.x_GLF_uniform_float_values[0].el;
      if ((x_59 < x_61)) {
        return;
      }
      float x_66 = x_9.x_GLF_uniform_float_values[1].el;
      float x_68 = x_9.x_GLF_uniform_float_values[1].el;
      if ((x_66 > x_68)) {
        return;
      }
      discard;
    }
    float x_73 = x_9.x_GLF_uniform_float_values[1].el;
    float x_75 = x_9.x_GLF_uniform_float_values[0].el;
    if ((x_73 > x_75)) {
      int x_80 = x_6.x_GLF_uniform_int_values[0].el;
      int x_83 = x_6.x_GLF_uniform_int_values[1].el;
      int x_86 = x_6.x_GLF_uniform_int_values[1].el;
      int x_89 = x_6.x_GLF_uniform_int_values[0].el;
      x_GLF_color = vec4(float(x_80), float(x_83), float(x_86), float(x_89));
      break;
    }
    float x_93 = x_9.x_GLF_uniform_float_values[0].el;
    if ((x_93 < 0.0f)) {
      discard;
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
ERROR: 0:82: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:82: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



