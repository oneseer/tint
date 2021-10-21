SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 zeroOne;
};

uniform buf0 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec2 v = vec2(0.0f, 0.0f);
  float d = 0.0f;
  vec2 x_37 = x_6.zeroOne;
  v = lerp(vec2(2.0f, 3.0f), vec2(4.0f, 5.0f), x_37);
  d = distance(v, vec2(2.0f, 5.0f));
  if ((d < 0.100000001f)) {
    float x_47 = v.x;
    float x_50 = v.y;
    x_GLF_color = vec4((x_47 - 1.0f), (x_50 - 5.0f), 0.0f, 1.0f);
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
ERROR: 0:15: 'lerp' : no matching overloaded function found 
ERROR: 0:15: 'assign' :  cannot convert from ' const float' to ' temp mediump 2-component vector of float'
ERROR: 0:15: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



