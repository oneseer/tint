SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[3];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

uniform buf1 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_9;

void main_1() {
  vec2 v0 = vec2(0.0f, 0.0f);
  vec2 v1 = vec2(0.0f, 0.0f);
  float x_37 = x_6.x_GLF_uniform_float_values[2].el;
  v0 = vec2(x_37, 3.799999952f);
  vec2 x_39 = v0;
  float x_43 = x_6.x_GLF_uniform_float_values[1].el;
  v1 = clamp((x_39 - vec2(1.0f, 1.0f)), vec2(0.0f, 0.0f), vec2(x_43, x_43));
  vec2 x_47 = v1;
  float x_49 = x_6.x_GLF_uniform_float_values[0].el;
  float x_51 = x_6.x_GLF_uniform_float_values[1].el;
  if (all((x_47 == vec2(x_49, x_51)))) {
    int x_59 = x_9.x_GLF_uniform_int_values[0].el;
    int x_62 = x_9.x_GLF_uniform_int_values[1].el;
    int x_65 = x_9.x_GLF_uniform_int_values[1].el;
    int x_68 = x_9.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_59), float(x_62), float(x_65), float(x_68));
  } else {
    int x_72 = x_9.x_GLF_uniform_int_values[1].el;
    float x_73 = float(x_72);
    x_GLF_color = vec4(x_73, x_73, x_73, x_73);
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
ERROR: 0:32: 'all' : no matching overloaded function found 
ERROR: 0:32: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



