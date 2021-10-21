SKIP: FAILED

#version 310 es
precision mediump float;

struct tint_padded_array_element {
  float el;
};
struct buf1 {
  tint_padded_array_element x_GLF_uniform_float_values[4];
};
struct tint_padded_array_element_1 {
  int el;
};
struct buf0 {
  tint_padded_array_element_1 x_GLF_uniform_int_values[2];
};

vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_7;
uniform buf0 x_12;

float func_f1_(inout float b) {
  float x_90 = x_7.x_GLF_uniform_float_values[0].el;
  float x_92 = x_7.x_GLF_uniform_float_values[0].el;
  float x_94 = x_7.x_GLF_uniform_float_values[1].el;
  x_GLF_color = vec4(x_90, x_92, x_94, 1.0f);
  x_GLF_color = x_GLF_color;
  float x_98 = x_7.x_GLF_uniform_float_values[0].el;
  float x_99 = b;
  if ((x_98 >= x_99)) {
    float x_104 = x_7.x_GLF_uniform_float_values[0].el;
    return x_104;
  }
  float x_106 = x_7.x_GLF_uniform_float_values[2].el;
  return x_106;
}

void main_1() {
  float a = 0.0f;
  float param = 0.0f;
  float param_1 = 0.0f;
  bool x_71 = false;
  bool x_72_phi = false;
  float x_44 = x_7.x_GLF_uniform_float_values[0].el;
  param = x_44;
  float x_45 = func_f1_(param);
  a = x_45;
  float x_47 = x_7.x_GLF_uniform_float_values[0].el;
  float x_49 = x_7.x_GLF_uniform_float_values[0].el;
  param_1 = (x_47 + x_49);
  float x_51 = func_f1_(param_1);
  a = (a + x_51);
  float x_54 = a;
  float x_56 = x_7.x_GLF_uniform_float_values[3].el;
  bool x_57 = (x_54 == x_56);
  x_72_phi = x_57;
  if (x_57) {
    vec4 x_60 = x_GLF_color;
    float x_62 = x_7.x_GLF_uniform_float_values[0].el;
    float x_64 = x_7.x_GLF_uniform_float_values[0].el;
    float x_66 = x_7.x_GLF_uniform_float_values[1].el;
    float x_68 = x_7.x_GLF_uniform_float_values[0].el;
    x_71 = all((x_60 == vec4(x_62, x_64, x_66, x_68)));
    x_72_phi = x_71;
  }
  if (x_72_phi) {
    int x_15 = x_12.x_GLF_uniform_int_values[0].el;
    int x_16 = x_12.x_GLF_uniform_int_values[1].el;
    int x_17 = x_12.x_GLF_uniform_int_values[1].el;
    int x_18 = x_12.x_GLF_uniform_int_values[0].el;
    x_GLF_color = vec4(float(x_15), float(x_16), float(x_17), float(x_18));
  } else {
    int x_19 = x_12.x_GLF_uniform_int_values[1].el;
    float x_86 = float(x_19);
    x_GLF_color = vec4(x_86, x_86, x_86, x_86);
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
ERROR: 0:62: 'all' : no matching overloaded function found 
ERROR: 0:62: 'assign' :  cannot convert from ' const float' to ' temp bool'
ERROR: 0:62: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



