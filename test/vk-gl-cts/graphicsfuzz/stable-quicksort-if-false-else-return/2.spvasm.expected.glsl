#version 310 es
precision mediump float;

struct QuicksortObject {
  int numbers[10];
};
struct buf0 {
  vec2 resolution;
};

QuicksortObject obj = QuicksortObject(int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
vec4 x_GLF_FragCoord = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_pos = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  vec2 resolution;
} x_34;
vec4 frag_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

int performPartition_i1_i1_(inout int l, inout int h) {
  int x_314 = 0;
  int x_315 = 0;
  int pivot = 0;
  int i_1 = 0;
  int j_1 = 0;
  int param = 0;
  int param_1 = 0;
  int param_2 = 0;
  int param_3 = 0;
  int x_316 = h;
  int x_318 = obj.numbers[x_316];
  pivot = x_318;
  int x_319 = l;
  i_1 = (x_319 - 1);
  int x_321 = l;
  j_1 = x_321;
  while (true) {
    int x_326 = j_1;
    int x_327 = h;
    if ((x_326 <= (x_327 - 1))) {
    } else {
      break;
    }
    int x_333 = obj.numbers[j_1];
    if ((x_333 <= pivot)) {
      i_1 = (i_1 + 1);
      param = i_1;
      param_1 = j_1;
      int x_344 = obj.numbers[param];
      x_315 = x_344;
      int x_345 = param;
      int x_348 = obj.numbers[param_1];
      obj.numbers[x_345] = x_348;
      obj.numbers[param_1] = x_315;
    }
    {
      j_1 = (j_1 + 1);
    }
  }
  param_2 = (i_1 + 1);
  int x_357 = h;
  param_3 = x_357;
  int x_360 = obj.numbers[param_2];
  x_314 = x_360;
  int x_361 = param_2;
  int x_364 = obj.numbers[param_3];
  obj.numbers[x_361] = x_364;
  obj.numbers[param_3] = x_314;
  if (false) {
  } else {
    return (i_1 + 1);
  }
  return 0;
}

void main_1() {
  int x_91 = 0;
  int x_92 = 0;
  int x_93 = 0;
  int x_94[10] = int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  int x_95 = 0;
  int x_96 = 0;
  int x_97 = 0;
  int i_2 = 0;
  vec2 uv = vec2(0.0f, 0.0f);
  vec3 color = vec3(0.0f, 0.0f, 0.0f);
  x_GLF_FragCoord = ((x_GLF_pos + vec4(1.0f, 1.0f, 0.0f, 0.0f)) * vec4(128.0f, 128.0f, 1.0f, 1.0f));
  i_2 = 0;
  {
    for(; (i_2 < 10); i_2 = (i_2 + 1)) {
      obj.numbers[i_2] = (10 - i_2);
      int x_112 = i_2;
      int x_115 = obj.numbers[i_2];
      int x_118 = obj.numbers[i_2];
      obj.numbers[x_112] = (x_115 * x_118);
    }
  }
  x_91 = 0;
  x_92 = 9;
  x_93 = -1;
  int x_124 = (x_93 + 1);
  x_93 = x_124;
  x_94[x_124] = x_91;
  int x_128 = (x_93 + 1);
  x_93 = x_128;
  x_94[x_128] = x_92;
  while (true) {
    if ((x_93 >= 0)) {
    } else {
      break;
    }
    int x_138 = x_93;
    x_93 = (x_138 - 1);
    int x_141 = x_94[x_138];
    x_92 = x_141;
    int x_142 = x_93;
    x_93 = (x_142 - 1);
    int x_145 = x_94[x_142];
    x_91 = x_145;
    x_96 = x_91;
    x_97 = x_92;
    int x_148 = performPartition_i1_i1_(x_96, x_97);
    x_95 = x_148;
    if (((x_95 - 1) > x_91)) {
      int x_156 = (x_93 + 1);
      x_93 = x_156;
      x_94[x_156] = x_91;
      int x_160 = (x_93 + 1);
      x_93 = x_160;
      x_94[x_160] = (x_95 - 1);
    }
    if (((x_95 + 1) < x_92)) {
      int x_171 = (x_93 + 1);
      x_93 = x_171;
      x_94[x_171] = (x_95 + 1);
      int x_176 = (x_93 + 1);
      x_93 = x_176;
      x_94[x_176] = x_92;
    }
  }
  vec4 x_179 = x_GLF_FragCoord;
  vec2 x_182 = x_34.resolution;
  uv = (vec2(x_179.x, x_179.y) / x_182);
  color = vec3(1.0f, 2.0f, 3.0f);
  int x_185 = obj.numbers[0];
  float x_188 = color.x;
  color.x = (x_188 + float(x_185));
  float x_192 = uv.x;
  if ((x_192 > 0.25f)) {
    int x_197 = obj.numbers[1];
    float x_200 = color.x;
    color.x = (x_200 + float(x_197));
  }
  float x_204 = uv.x;
  if ((x_204 > 0.5f)) {
    int x_209 = obj.numbers[2];
    float x_212 = color.y;
    color.y = (x_212 + float(x_209));
  }
  float x_216 = uv.x;
  if ((x_216 > 0.75f)) {
    int x_221 = obj.numbers[3];
    float x_224 = color.z;
    color.z = (x_224 + float(x_221));
  }
  int x_228 = obj.numbers[4];
  float x_231 = color.y;
  color.y = (x_231 + float(x_228));
  float x_235 = uv.y;
  if ((x_235 > 0.25f)) {
    int x_240 = obj.numbers[5];
    float x_243 = color.x;
    color.x = (x_243 + float(x_240));
  }
  float x_247 = uv.y;
  if ((x_247 > 0.5f)) {
    int x_252 = obj.numbers[6];
    float x_255 = color.y;
    color.y = (x_255 + float(x_252));
  }
  float x_259 = uv.y;
  if ((x_259 > 0.75f)) {
    int x_264 = obj.numbers[7];
    float x_267 = color.z;
    color.z = (x_267 + float(x_264));
  }
  int x_271 = obj.numbers[8];
  float x_274 = color.z;
  color.z = (x_274 + float(x_271));
  float x_278 = uv.x;
  float x_280 = uv.y;
  if ((abs((x_278 - x_280)) < 0.25f)) {
    int x_287 = obj.numbers[9];
    float x_290 = color.x;
    color.x = (x_290 + float(x_287));
  }
  vec3 x_294 = normalize(color);
  frag_color = vec4(x_294.x, x_294.y, x_294.z, 1.0f);
  tint_symbol = x_GLF_pos;
  return;
}

struct main_out {
  vec4 frag_color_1;
  vec4 tint_symbol;
};
struct tint_symbol_3 {
  vec4 x_GLF_pos_param;
};
struct tint_symbol_4 {
  vec4 frag_color_1;
  vec4 tint_symbol;
};

main_out tint_symbol_1_inner(vec4 x_GLF_pos_param) {
  x_GLF_pos = x_GLF_pos_param;
  main_1();
  main_out tint_symbol_5 = main_out(frag_color, tint_symbol);
  return tint_symbol_5;
}

tint_symbol_4 tint_symbol_1(tint_symbol_3 tint_symbol_2) {
  main_out inner_result = tint_symbol_1_inner(tint_symbol_2.x_GLF_pos_param);
  tint_symbol_4 wrapper_result = tint_symbol_4(vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  wrapper_result.frag_color_1 = inner_result.frag_color_1;
  wrapper_result.tint_symbol = inner_result.tint_symbol;
  return wrapper_result;
}
in vec4 x_GLF_pos_param;
out vec4 frag_color_1;
void main() {
  tint_symbol_3 inputs;
  inputs.x_GLF_pos_param = x_GLF_pos_param;
  tint_symbol_4 outputs;
  outputs = tint_symbol_1(inputs);
  frag_color_1 = outputs.frag_color_1;
  gl_Position = outputs.tint_symbol;
  gl_Position.y = -gl_Position.y;
}


