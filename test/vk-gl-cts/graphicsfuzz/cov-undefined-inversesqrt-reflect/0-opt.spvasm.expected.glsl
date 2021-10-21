SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[1];
};
struct buf1 {
  vec2 v1;
};

uniform buf0 x_6;
uniform buf1 x_8;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  mat2 m24 = mat2(0.0f, 0.0f, 0.0f, 0.0f);
  float a = 0.0f;
  vec2 v2 = vec2(0.0f, 0.0f);
  vec2 v3 = vec2(0.0f, 0.0f);
  float x_40 = x_6.x_GLF_uniform_float_values[0].el;
  float x_42 = x_6.x_GLF_uniform_float_values[0].el;
  float x_44 = x_8.v1.x;
  float x_47 = x_6.x_GLF_uniform_float_values[0].el;
  m24 = mat2(vec2(x_40, x_42), vec2((x_44 * 1.0f), x_47));
  a = m24[0u].x;
  v2 = vec2(asfloat(0x7fc00000u), 1.0f);
  vec2 x_53 = v2;
  vec2 x_55 = vec2(a, 1.0f);
  v3 = reflect(x_53, x_55);
  float x_58 = x_6.x_GLF_uniform_float_values[0].el;
  vec2 x_59 = v3;
  float x_61 = x_6.x_GLF_uniform_float_values[0].el;
  x_GLF_color = vec4(x_58, x_59.x, x_59.y, x_61);
  float x_66 = x_8.v1.y;
  float x_68 = x_6.x_GLF_uniform_float_values[0].el;
  if ((x_66 == x_68)) {
    vec4 x_73 = x_GLF_color;
    x_GLF_color = vec4(x_73.x, vec2(0.0f, 0.0f).x, vec2(0.0f, 0.0f).y, x_73.w);
  } else {
    x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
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
ERROR: 0:29: 'asfloat' : no matching overloaded function found 
ERROR: 0:29: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



