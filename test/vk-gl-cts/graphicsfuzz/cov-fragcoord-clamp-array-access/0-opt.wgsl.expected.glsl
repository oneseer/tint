SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[1];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[4];
};

uniform buf0 x_7;
uniform buf1 x_10;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 data[2] = vec4[2](vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  int b = 0;
  int y = 0;
  int i = 0;
  float x_42 = x_7.x_GLF_uniform_float_values[0].el;
  float x_45 = x_7.x_GLF_uniform_float_values[0].el;
  vec4 tint_symbol_5[2] = vec4[2](vec4(x_42, x_42, x_42, x_42), vec4(x_45, x_45, x_45, x_45));
  data = tint_symbol_5;
  int x_49 = x_10.x_GLF_uniform_int_values[1].el;
  b = x_49;
  float x_51 = tint_symbol.y;
  int x_54 = x_10.x_GLF_uniform_int_values[1].el;
  float x_56 = tint_symbol.y;
  int x_60 = x_10.x_GLF_uniform_int_values[1].el;
  y = clamp(int(x_51), (x_54 | int(x_56)), x_60);
  int x_63 = x_10.x_GLF_uniform_int_values[1].el;
  i = x_63;
  while (true) {
    bool x_82 = false;
    bool x_83_phi = false;
    int x_68 = i;
    int x_70 = x_10.x_GLF_uniform_int_values[0].el;
    if ((x_68 < x_70)) {
    } else {
      break;
    }
    int x_73 = b;
    int x_75 = x_10.x_GLF_uniform_int_values[0].el;
    bool x_76 = (x_73 > x_75);
    x_83_phi = x_76;
    if (x_76) {
      int x_79 = y;
      int x_81 = x_10.x_GLF_uniform_int_values[1].el;
      x_82 = (x_79 > x_81);
      x_83_phi = x_82;
    }
    if (x_83_phi) {
      break;
    }
    b = (b + 1);
    {
      i = (i + 1);
    }
  }
  int x_90 = b;
  int x_92 = x_10.x_GLF_uniform_int_values[0].el;
  if ((x_90 == x_92)) {
    int x_97 = x_10.x_GLF_uniform_int_values[2].el;
    int x_99 = x_10.x_GLF_uniform_int_values[1].el;
    int x_101 = x_10.x_GLF_uniform_int_values[3].el;
    int x_104 = x_10.x_GLF_uniform_int_values[1].el;
    int x_107 = x_10.x_GLF_uniform_int_values[2].el;
    int x_110 = x_10.x_GLF_uniform_int_values[2].el;
    int x_113 = x_10.x_GLF_uniform_int_values[1].el;
    data[clamp(x_97, x_99, x_101)] = vec4(float(x_104), float(x_107), float(x_110), float(x_113));
  }
  int x_118 = x_10.x_GLF_uniform_int_values[1].el;
  vec4 x_120 = data[x_118];
  x_GLF_color = vec4(x_120.x, x_120.y, x_120.z, x_120.w);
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
ERROR: 0:95: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:95: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



