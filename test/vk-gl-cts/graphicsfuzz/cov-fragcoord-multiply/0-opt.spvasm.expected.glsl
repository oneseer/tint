SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[1];
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_9;

void main_1() {
  ivec2 icoord = ivec2(0, 0);
  float x_40 = 0.0f;
  ivec2 icoord_1 = ivec2(0, 0);
  float x_42 = tint_symbol.x;
  float x_44 = x_6.x_GLF_uniform_float_values[1].el;
  float x_47 = x_6.x_GLF_uniform_float_values[0].el;
  if (((x_42 * x_44) > x_47)) {
    vec4 x_52 = tint_symbol;
    float x_55 = x_6.x_GLF_uniform_float_values[1].el;
    float x_58 = x_6.x_GLF_uniform_float_values[0].el;
    float x_60 = x_6.x_GLF_uniform_float_values[2].el;
    icoord = ivec2(((vec2(x_52.x, x_52.y) * x_55) - vec2(x_58, x_60)));
    float x_65 = x_6.x_GLF_uniform_float_values[2].el;
    float x_67 = x_6.x_GLF_uniform_float_values[3].el;
    int x_69 = icoord.x;
    int x_71 = icoord.y;
    int x_74 = x_9.x_GLF_uniform_int_values[0].el;
    if (((x_69 * x_71) != x_74)) {
      float x_80 = x_6.x_GLF_uniform_float_values[3].el;
      x_40 = x_80;
    } else {
      float x_82 = x_6.x_GLF_uniform_float_values[2].el;
      x_40 = x_82;
    }
    float x_83 = x_40;
    int x_85 = x_9.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(x_65, x_67, x_83, float(x_85));
  } else {
    vec4 x_88 = tint_symbol;
    float x_91 = x_6.x_GLF_uniform_float_values[1].el;
    float x_94 = x_6.x_GLF_uniform_float_values[0].el;
    float x_96 = x_6.x_GLF_uniform_float_values[2].el;
    icoord_1 = ivec2(((vec2(x_88.x, x_88.y) * x_91) - vec2(x_94, x_96)));
    float x_101 = x_6.x_GLF_uniform_float_values[3].el;
    float x_103 = x_6.x_GLF_uniform_float_values[3].el;
    int x_105 = icoord_1.x;
    float x_108 = x_6.x_GLF_uniform_float_values[3].el;
    x_GLF_color = vec4(x_101, x_103, float(x_105), x_108);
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
ERROR: 0:75: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:75: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



