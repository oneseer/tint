SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf0 {
  tint_padded_array_element x_GLF_uniform_float_values[7];
};

uniform buf0 x_6;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 v1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 v2 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 v3 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 v4 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  bool x_69 = false;
  bool x_77 = false;
  bool x_85 = false;
  bool x_93 = false;
  bool x_70_phi = false;
  bool x_78_phi = false;
  bool x_86_phi = false;
  bool x_94_phi = false;
  float x_41 = x_6.x_GLF_uniform_float_values[2].el;
  float x_43 = x_6.x_GLF_uniform_float_values[2].el;
  float x_45 = x_6.x_GLF_uniform_float_values[0].el;
  float x_47 = x_6.x_GLF_uniform_float_values[2].el;
  v1 = vec4(x_41, x_43, x_45, x_47);
  v2 = vec4(1.570796371f, 1.119769573f, asfloat(0x7fc00000u), 0.927295208f);
  float x_50 = x_6.x_GLF_uniform_float_values[0].el;
  v3 = vec4(x_50, x_50, x_50, x_50);
  v4 = smoothstep(v1, v2, v3);
  vec4 x_56 = v4;
  x_GLF_color = vec4(x_56.x, x_56.y, x_56.w, x_56.x);
  float x_59 = v4.x;
  float x_61 = x_6.x_GLF_uniform_float_values[4].el;
  bool x_62 = (x_59 > x_61);
  x_70_phi = x_62;
  if (x_62) {
    float x_66 = v4.x;
    float x_68 = x_6.x_GLF_uniform_float_values[5].el;
    x_69 = (x_66 < x_68);
    x_70_phi = x_69;
  }
  bool x_70 = x_70_phi;
  x_78_phi = x_70;
  if (x_70) {
    float x_74 = v4.y;
    float x_76 = x_6.x_GLF_uniform_float_values[3].el;
    x_77 = (x_74 > x_76);
    x_78_phi = x_77;
  }
  bool x_78 = x_78_phi;
  x_86_phi = x_78;
  if (x_78) {
    float x_82 = v4.y;
    float x_84 = x_6.x_GLF_uniform_float_values[6].el;
    x_85 = (x_82 < x_84);
    x_86_phi = x_85;
  }
  bool x_86 = x_86_phi;
  x_94_phi = x_86;
  if (x_86) {
    float x_90 = v4.w;
    float x_92 = x_6.x_GLF_uniform_float_values[0].el;
    x_93 = (x_90 == x_92);
    x_94_phi = x_93;
  }
  if (x_94_phi) {
    float x_99 = x_6.x_GLF_uniform_float_values[0].el;
    float x_101 = x_6.x_GLF_uniform_float_values[1].el;
    float x_103 = x_6.x_GLF_uniform_float_values[1].el;
    float x_105 = x_6.x_GLF_uniform_float_values[0].el;
    x_GLF_color = vec4(x_99, x_101, x_103, x_105);
  } else {
    float x_108 = x_6.x_GLF_uniform_float_values[1].el;
    x_GLF_color = vec4(x_108, x_108, x_108, x_108);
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
ERROR: 0:32: 'asfloat' : no matching overloaded function found 
ERROR: 0:32: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



