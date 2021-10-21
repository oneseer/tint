SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  int el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_int_values[5];
};
struct tint_padded_array_element_1 {
  float el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_float_values[2];
};

uniform buf1 x_6;
uniform buf0 x_9;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec4 v = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  int i = 0;
  int x_40 = x_6.x_GLF_uniform_int_values[1].el;
  int x_43 = x_6.x_GLF_uniform_int_values[2].el;
  int x_46 = x_6.x_GLF_uniform_int_values[3].el;
  int x_49 = x_6.x_GLF_uniform_int_values[0].el;
  v = vec4(float(x_40), float(x_43), float(x_46), float(x_49));
  int x_53 = x_6.x_GLF_uniform_int_values[4].el;
  i = x_53;
  while (true) {
    int x_58 = i;
    int x_60 = x_6.x_GLF_uniform_int_values[0].el;
    if ((x_58 < x_60)) {
    } else {
      break;
    }
    vec4 x_63 = v;
    vec4 x_64 = v;
    vec4 x_65 = v;
    vec4 x_66 = v;
    int x_88 = i;
    float x_92 = x_9.x_GLF_uniform_float_values[0].el;
    if ((mat4(vec4(x_63.x, x_63.y, x_63.z, x_63.w), vec4(x_64.x, x_64.y, x_64.z, x_64.w), vec4(x_65.x, x_65.y, x_65.z, x_65.w), vec4(x_66.x, x_66.y, x_66.z, x_66.w))[0u][x_88] > x_92)) {
      int x_96 = i;
      vec4 x_97 = v;
      float x_99 = x_9.x_GLF_uniform_float_values[1].el;
      float x_102 = x_9.x_GLF_uniform_float_values[0].el;
      int x_106 = x_6.x_GLF_uniform_int_values[1].el;
      v[x_96] = clamp(x_97, vec4(x_99, x_99, x_99, x_99), vec4(x_102, x_102, x_102, x_102))[x_106];
    }
    {
      i = (i + 1);
    }
  }
  vec4 x_111 = v;
  int x_113 = x_6.x_GLF_uniform_int_values[1].el;
  float x_114 = float(x_113);
  if (all((x_111 == vec4(x_114, x_114, x_114, x_114)))) {
    int x_122 = x_6.x_GLF_uniform_int_values[1].el;
    int x_125 = x_6.x_GLF_uniform_int_values[4].el;
    int x_128 = x_6.x_GLF_uniform_int_values[4].el;
    int x_131 = x_6.x_GLF_uniform_int_values[1].el;
    x_GLF_color = vec4(float(x_122), float(x_125), float(x_128), float(x_131));
  } else {
    int x_135 = x_6.x_GLF_uniform_int_values[4].el;
    float x_136 = float(x_135);
    x_GLF_color = vec4(x_136, x_136, x_136, x_136);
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
ERROR: 0:59: 'all' : no matching overloaded function found 
ERROR: 0:59: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



