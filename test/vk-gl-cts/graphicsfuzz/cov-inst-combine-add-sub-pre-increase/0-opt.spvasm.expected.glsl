SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[3];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[1];
};

uniform buf1 x_8;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_12;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int f1_() {
  int i = 0;
  int A[10] = int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  int a = 0;
  int x_56 = x_8.x_GLF_uniform_int_values[2].el;
  i = x_56;
  while (true) {
    int x_61 = i;
    int x_63 = x_8.x_GLF_uniform_int_values[0].el;
    if ((x_61 < x_63)) {
    } else {
      break;
    }
    int x_66 = i;
    int x_68 = x_8.x_GLF_uniform_int_values[2].el;
    A[x_66] = x_68;
    {
      i = (i + 1);
    }
  }
  a = -1;
  float x_73 = tint_symbol.y;
  float x_75 = x_12.x_GLF_uniform_float_values[0].el;
  if ((x_73 >= x_75)) {
    int x_80 = (a + 1);
    a = x_80;
    int x_82 = x_8.x_GLF_uniform_int_values[1].el;
    A[x_80] = x_82;
  }
  int x_85 = x_8.x_GLF_uniform_int_values[2].el;
  int x_87 = A[x_85];
  int x_89 = x_8.x_GLF_uniform_int_values[1].el;
  if ((x_87 == x_89)) {
    int x_95 = (a + 1);
    a = x_95;
    int x_97 = A[x_95];
    return x_97;
  } else {
    int x_99 = x_8.x_GLF_uniform_int_values[1].el;
    return x_99;
  }
  return 0;
}

void main_1() {
  int i_1 = 0;
  int x_42 = f1_();
  i_1 = x_42;
  int x_44 = x_8.x_GLF_uniform_int_values[1].el;
  int x_46 = i_1;
  int x_48 = i_1;
  int x_51 = x_8.x_GLF_uniform_int_values[1].el;
  x_GLF_color = vec4(float(x_44), float(x_46), float(x_48), float(x_51));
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
ERROR: 0:88: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:88: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



