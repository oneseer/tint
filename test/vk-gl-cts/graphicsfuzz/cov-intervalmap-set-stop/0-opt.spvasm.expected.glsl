SKIP: FAILED

#version 310 es
precision mediump float;

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

vec3 func_() {
  vec2 v = vec2(0.0f, 0.0f);
  int i = 0;
  int k = 0;
  v = vec2(1.0f, 1.0f);
  i = 0;
  k = 0;
  {
    for(; (k < 2); k = (k + 1)) {
      float x_94 = v.y;
      if (((x_94 + 1.0f) > 4.0f)) {
        break;
      }
      v.y = 1.0f;
      i = (i + 1);
    }
  }
  if ((i < 10)) {
    return vec3(1.0f, 0.0f, 0.0f);
  } else {
    return vec3(0.0f, 0.0f, 1.0f);
  }
  return vec3(0.0f, 0.0f, 0.0f);
}

void main_1() {
  int j = 0;
  vec3 data[2] = vec3[2](vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f));
  int j_1 = 0;
  bool x_80 = false;
  bool x_81_phi = false;
  j = 0;
  {
    for(; (j < 1); j = (j + 1)) {
      int x_52 = j;
      vec3 x_53 = func_();
      data[x_52] = x_53;
    }
  }
  j_1 = 0;
  {
    for(; (j_1 < 1); j_1 = (j_1 + 1)) {
      int x_64 = j_1;
      vec3 x_67 = func_();
      data[((4 * x_64) + 1)] = x_67;
    }
  }
  vec3 x_72 = data[0];
  bool x_74 = all((x_72 == vec3(1.0f, 0.0f, 0.0f)));
  x_81_phi = x_74;
  if (x_74) {
    vec3 x_78 = data[1];
    x_80 = all((x_78 == vec3(1.0f, 0.0f, 0.0f)));
    x_81_phi = x_80;
  }
  if (x_81_phi) {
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
ERROR: 0:54: 'all' : no matching overloaded function found 
ERROR: 0:54: '=' :  cannot convert from ' const float' to ' temp bool'
ERROR: 0:54: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



