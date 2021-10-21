SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_int_values[5];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf1 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[3];
};

uniform buf0 x_6;
uniform buf1 x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 I = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 N = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 R = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 ref = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int x_40 = x_6.x_GLF_uniform_int_values[2].el;
  int x_43 = x_6.x_GLF_uniform_int_values[3].el;
  int x_46 = x_6.x_GLF_uniform_int_values[4].el;
  I = asfloat(uvec4(asuint(x_40), asuint(x_43), asuint(x_46), 92985u));
  float x_51 = x_9.x_GLF_uniform_float_values[1].el;
  N = vec4(x_51, x_51, x_51, x_51);
  R = reflect(I, vec4(0.5f, 0.5f, 0.5f, 0.5f));
  vec4 x_55 = I;
  float x_57 = x_9.x_GLF_uniform_float_values[2].el;
  ref = (x_55 - (N * (x_57 * dot(N, I))));
  vec4 x_65 = R;
  vec4 x_66 = ref;
  float x_69 = x_9.x_GLF_uniform_float_values[0].el;
  if ((distance(x_65, x_66) < x_69)) {
    int x_75 = x_6.x_GLF_uniform_int_values[0].el;
    int x_78 = x_6.x_GLF_uniform_int_values[1].el;
    int x_81 = x_6.x_GLF_uniform_int_values[1].el;
    int x_84 = x_6.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_75), float(x_78), float(x_81), float(x_84));
  } else {
    int x_88 = x_6.x_GLF_uniform_int_values[1].el;
    float x_89 = float(x_88);
    x_GLF_color = vec4(x_89, x_89, x_89, x_89);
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
  main_out tint_symbol_2 = main_out(x_GLF_color);
  return tint_symbol_2;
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
ERROR: 0:29: 'asuint' : no matching overloaded function found 
ERROR: 0:29: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



