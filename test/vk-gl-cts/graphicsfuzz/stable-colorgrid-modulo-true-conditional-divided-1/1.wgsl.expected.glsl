SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 resolution;
};
struct buf1 {
  vec2 injectionSwitch;
};

uniform buf0 x_10;
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf1 x_16;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

float compute_value_f1_f1_(inout float limit, inout float thirty_two) {
  float x_104 = 0.0f;
  float x_104_phi = 0.0f;
  int x_107_phi = 0;
  x_104_phi = -0.5f;
  x_107_phi = 1;
  while (true) {
    float x_126 = 0.0f;
    float x_125 = 0.0f;
    int x_108 = 0;
    float x_105_phi = 0.0f;
    x_104 = x_104_phi;
    int x_107 = x_107_phi;
    if ((x_107 < 800)) {
    } else {
      break;
    }
    float x_124 = 0.0f;
    float x_125_phi = 0.0f;
    if (((x_107 % 32) == 0)) {
      x_126 = (x_104 + 0.400000006f);
      x_105_phi = x_126;
    } else {
      float x_118 = thirty_two;
      x_125_phi = x_104;
      if (((float(x_107) % round(x_118)) <= 0.01f)) {
        x_124 = (x_104 + 100.0f);
        x_125_phi = x_124;
      }
      x_125 = x_125_phi;
      x_105_phi = x_125;
    }
    float x_105 = 0.0f;
    x_105 = x_105_phi;
    float x_128 = limit;
    if ((float(x_107) >= x_128)) {
      return x_105;
    }
    {
      x_108 = (x_107 + 1);
      x_104_phi = x_105;
      x_107_phi = x_108;
    }
  }
  return x_104;
}

void main_1() {
  vec3 c = vec3(0.0f, 0.0f, 0.0f);
  float param = 0.0f;
  float param_1 = 0.0f;
  float param_2 = 0.0f;
  float param_3 = 0.0f;
  vec3 x_54 = vec3(0.0f, 0.0f, 0.0f);
  int x_74_phi = 0;
  c = vec3(7.0f, 8.0f, 9.0f);
  float x_56 = x_10.resolution.x;
  float x_58 = round((x_56 * 0.125f));
  float x_60 = tint_symbol.x;
  param = x_60;
  param_1 = x_58;
  float x_61 = compute_value_f1_f1_(param, param_1);
  c.x = x_61;
  float x_64 = tint_symbol.y;
  param_2 = x_64;
  param_3 = x_58;
  float x_65 = compute_value_f1_f1_(param_2, param_3);
  c.y = x_65;
  float x_67 = c.x;
  x_54 = c;
  float x_70 = x_54.y;
  c.z = (x_67 + x_70);
  x_74_phi = 0;
  while (true) {
    int x_75 = 0;
    int x_74 = x_74_phi;
    if ((x_74 < 3)) {
    } else {
      break;
    }
    int x_80_save = x_74;
    float x_81 = c[x_80_save];
    if ((x_81 >= 1.0f)) {
      float x_86 = x_16.injectionSwitch.x;
      float x_88 = x_16.injectionSwitch.y;
      if ((x_86 > x_88)) {
        discard;
      }
      float x_92 = c[x_80_save];
      float x_93 = c[x_80_save];
      c[x_80_save] = (x_92 * x_93);
    }
    {
      x_75 = (x_74 + 1);
      x_74_phi = x_75;
    }
  }
  vec3 x_97 = normalize(abs(c));
  x_GLF_color = vec4(x_97.x, x_97.y, x_97.z, 1.0f);
  return;
}

struct main_out {
  vec4 x_GLF_color_1;
};
struct tint_symbol_3 {
  vec4 gl_FragCoord_param;
};
struct tint_symbol_4 {
  vec4 x_GLF_color_1;
};

main_out tint_symbol_1_inner(vec4 gl_FragCoord_param) {
  tint_symbol = gl_FragCoord_param;
  main_1();
  main_out tint_symbol_5 = main_out(x_GLF_color);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.gl_FragCoord_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.x_GLF_color_1 = inner_result.x_GLF_color_1;
  return wrapper_result;
}
out vec4 x_GLF_color_1;
void main() {
  tint_symbol_3 inputs;
  inputs.gl_FragCoord_param = gl_Position;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  x_GLF_color_1 = outputs.x_GLF_color_1;
}


Error parsing GLSL shader:
ERROR: 0:41: '%' :  wrong operand types: no operation '%' exists that takes a left-hand operand of type ' temp float' and a right operand of type ' global mediump float' (or there is no acceptable conversion)
ERROR: 0:41: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



