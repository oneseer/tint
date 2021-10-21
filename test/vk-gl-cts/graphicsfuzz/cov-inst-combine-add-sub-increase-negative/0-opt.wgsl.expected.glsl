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

uniform buf1 x_7;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_11;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  int i = 0;
  int arr[2] = int[2](0, 0);
  int a = 0;
  int x_40 = x_7.x_GLF_uniform_int_values[0].el;
  i = x_40;
  while (true) {
    int x_45 = i;
    int x_47 = x_7.x_GLF_uniform_int_values[2].el;
    if ((x_45 < x_47)) {
    } else {
      break;
    }
    int x_50 = i;
    int x_52 = x_7.x_GLF_uniform_int_values[0].el;
    arr[x_50] = x_52;
    {
      i = (i + 1);
    }
  }
  a = -1;
  float x_57 = tint_symbol.y;
  float x_59 = x_11.x_GLF_uniform_float_values[0].el;
  if (!((x_57 < x_59))) {
    int x_65 = (a + 1);
    a = x_65;
    int x_67 = x_7.x_GLF_uniform_int_values[1].el;
    arr[x_65] = x_67;
  }
  int x_70 = (a + 1);
  a = x_70;
  int x_72 = x_7.x_GLF_uniform_int_values[2].el;
  arr[x_70] = x_72;
  int x_75 = x_7.x_GLF_uniform_int_values[0].el;
  int x_77 = arr[x_75];
  int x_79 = x_7.x_GLF_uniform_int_values[1].el;
  if ((x_77 == x_79)) {
    int x_84 = a;
    int x_87 = x_7.x_GLF_uniform_int_values[0].el;
    int x_90 = x_7.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_84), float(x_87), float(x_90), float(a));
  } else {
    int x_96 = x_7.x_GLF_uniform_int_values[0].el;
    float x_97 = float(x_96);
    x_GLF_color = vec4(x_97, x_97, x_97, x_97);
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



