SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  int zero;
};

uniform buf0 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec2 a = vec2(0.0f, 0.0f);
  vec2 b = vec2(0.0f, 0.0f);
  a = vec2(1.0f, 1.0f);
  int x_38 = x_6.zero;
  if ((x_38 == 1)) {
    float x_43 = a.x;
    a.x = (x_43 + 1.0f);
  }
  float x_47 = a.y;
  b = (vec2(x_47, x_47) + vec2(2.0f, 3.0f));
  if (all((b == vec2(3.0f, 4.0f)))) {
    x_GLF_color = vec4(1.0f, 0.0f, 0.0f, 1.0f);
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
ERROR: 0:22: 'all' : no matching overloaded function found 
ERROR: 0:22: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



