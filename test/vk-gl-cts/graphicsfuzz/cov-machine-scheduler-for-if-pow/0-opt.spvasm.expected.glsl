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

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_8;
uniform buf0 x_12;
vec4 x_GLF_v1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  vec2 uv = vec2(0.0f, 0.0f);
  vec4 v1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  float a = 0.0f;
  int i = 0;
  vec4 x_49 = tint_symbol;
  uv = vec2(x_49.x, x_49.y);
  float x_52 = x_8.x_GLF_uniform_float_values[0].el;
  v1 = vec4(x_52, x_52, x_52, x_52);
  float x_55 = uv.y;
  float x_57 = x_8.x_GLF_uniform_float_values[0].el;
  if ((x_55 >= x_57)) {
    float x_62 = x_8.x_GLF_uniform_float_values[2].el;
    v1.x = x_62;
    float x_65 = x_8.x_GLF_uniform_float_values[0].el;
    v1.y = x_65;
    float x_68 = x_8.x_GLF_uniform_float_values[0].el;
    v1.z = x_68;
    float x_71 = x_8.x_GLF_uniform_float_values[2].el;
    v1.w = x_71;
  }
  float x_74 = x_8.x_GLF_uniform_float_values[2].el;
  a = x_74;
  int x_15 = x_12.x_GLF_uniform_int_values[1].el;
  i = x_15;
  while (true) {
    int x_16 = i;
    int x_17 = x_12.x_GLF_uniform_int_values[0].el;
    if ((x_16 < x_17)) {
    } else {
      break;
    }
    float x_84 = x_8.x_GLF_uniform_float_values[2].el;
    float x_86 = x_8.x_GLF_uniform_float_values[0].el;
    if ((x_84 < x_86)) {
      discard;
    }
    float x_91 = v1.x;
    float x_93 = v1.y;
    float x_96 = v1.z;
    float x_99 = v1.w;
    float x_102 = x_8.x_GLF_uniform_float_values[3].el;
    a = pow((((x_91 + x_93) + x_96) + x_99), x_102);
    {
      i = (i + 1);
    }
  }
  float x_104 = a;
  float x_106 = x_8.x_GLF_uniform_float_values[1].el;
  if ((x_104 == x_106)) {
    x_GLF_v1 = v1;
  } else {
    int x_20 = x_12.x_GLF_uniform_int_values[1].el;
    float x_113 = float(x_20);
    x_GLF_v1 = vec4(x_113, x_113, x_113, x_113);
  }
  return;
}

struct main_out {
  vec4 x_GLF_v1_1;
};
struct tint_symbol_3 {
  vec4 gl_FragCoord_param;
};
struct tint_symbol_4 {
  vec4 x_GLF_v1_1;
};

main_out tint_symbol_1_inner(vec4 gl_FragCoord_param) {
  tint_symbol = gl_FragCoord_param;
  main_1();
  main_out tint_symbol_5 = main_out(x_GLF_v1);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.gl_FragCoord_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_v1_1 = inner_result.x_GLF_v1_1;
  return wrapper_result;
}
out vec4 x_GLF_v1_1;
void main() {
  tint_symbol_3 inputs;
  inputs.gl_FragCoord_param = gl_Position;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_v1_1 = outputs.x_GLF_v1_1;
}


Error parsing GLSL shader:
ERROR: 0:91: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:91: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



