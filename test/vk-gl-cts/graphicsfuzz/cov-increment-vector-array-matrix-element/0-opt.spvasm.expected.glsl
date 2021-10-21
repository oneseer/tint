SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[4];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[2];
};

uniform buf0 x_6;
uniform buf1 x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  mat3 m = mat3(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  int a = 0;
  vec3 arr[2] = vec3[2](vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f));
  vec3 v = vec3(0.0f, 0.0f, 0.0f);
  int x_45 = x_6.x_GLF_uniform_int_values[0].el;
  float x_46 = float(x_45);
  m = mat3(vec3(x_46, 0.0f, 0.0f), vec3(0.0f, x_46, 0.0f), vec3(0.0f, 0.0f, x_46));
  int x_52 = x_6.x_GLF_uniform_int_values[0].el;
  a = x_52;
  int x_53 = a;
  int x_54 = a;
  float x_56 = x_9.x_GLF_uniform_float_values[0].el;
  m[x_53][x_54] = x_56;
  vec3 x_59 = m[1];
  vec3 x_61 = m[1];
  vec3 tint_symbol_2[2] = vec3[2](x_59, x_61);
  arr = tint_symbol_2;
  float x_64 = x_9.x_GLF_uniform_float_values[1].el;
  v = vec3(x_64, x_64, x_64);
  vec3 x_68 = arr[a];
  v = (v + x_68);
  vec3 x_71 = v;
  int x_73 = x_6.x_GLF_uniform_int_values[1].el;
  int x_76 = x_6.x_GLF_uniform_int_values[2].el;
  int x_79 = x_6.x_GLF_uniform_int_values[1].el;
  if (all((x_71 == vec3(float(x_73), float(x_76), float(x_79))))) {
    int x_88 = x_6.x_GLF_uniform_int_values[0].el;
    int x_91 = x_6.x_GLF_uniform_int_values[3].el;
    int x_94 = x_6.x_GLF_uniform_int_values[3].el;
    int x_97 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_88), float(x_91), float(x_94), float(x_97));
  } else {
    int x_101 = x_6.x_GLF_uniform_int_values[3].el;
    float x_102 = float(x_101);
    x_GLF_color = vec4(x_102, x_102, x_102, x_102);
  }
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_1 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_inner() {
  main_1();
  main_out tint_symbol_3 = main_out(x_GLF_color);
  return tint_symbol_3;
}

tint_symbol_1 tint_symbol() {
  main_out inner_result = tint_symbol_inner();
  tint_symbol_1 wrapper_result = tint_symbol_1(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_1 outputs;
  outputs = tint_symbol();
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


Error parsing GLSL shader:
ERROR: 0:47: 'all' : no matching overloaded function found 
ERROR: 0:47: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



