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

void main_1() {
  int x_90 = 0;
  int x_91 = 0;
  int x_92 = 0;
  int x_93 = 0;
  int x_94 = 0;
  int x_95 = 0;
  int x_96 = 0;
  int x_97 = 0;
  int x_98 = 0;
  int x_99 = 0;
  int x_100 = 0;
  int x_101 = 0;
  int x_102 = 0;
  int x_103[10] = int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  int x_104 = 0;
  int x_105 = 0;
  int x_106 = 0;
  int i_2 = 0;
  vec2 uv = vec2(0.0f, 0.0f);
  vec3 color = vec3(0.0f, 0.0f, 0.0f);
  x_GLF_FragCoord = ((x_GLF_pos + vec4(1.0f, 1.0f, 0.0f, 0.0f)) * vec4(128.0f, 128.0f, 1.0f, 1.0f));
  i_2 = 0;
  {
    for(; (i_2 < 10); i_2 = (i_2 + 1)) {
      obj.numbers[i_2] = (10 - i_2);
      int x_121 = i_2;
      int x_124 = obj.numbers[i_2];
      int x_127 = obj.numbers[i_2];
      obj.numbers[x_121] = (x_124 * x_127);
    }
  }
  x_100 = 0;
  x_101 = 9;
  x_102 = -1;
  int x_133 = (x_102 + 1);
  x_102 = x_133;
  x_103[x_133] = x_100;
  int x_137 = (x_102 + 1);
  x_102 = x_137;
  x_103[x_137] = x_101;
  while (true) {
    if ((x_102 >= 0)) {
    } else {
      break;
    }
    int x_147 = x_102;
    x_102 = (x_147 - 1);
    int x_150 = x_103[x_147];
    x_101 = x_150;
    int x_151 = x_102;
    x_102 = (x_151 - 1);
    int x_154 = x_103[x_151];
    x_100 = x_154;
    x_105 = x_100;
    x_106 = x_101;
    int x_159 = obj.numbers[x_106];
    x_92 = x_159;
    x_93 = (x_105 - 1);
    x_94 = x_105;
    {
      for(; (x_94 <= (x_106 - 1)); x_94 = (x_94 + 1)) {
        int x_174 = obj.numbers[x_94];
        if ((x_174 <= x_92)) {
          x_93 = (x_93 + 1);
          x_95 = x_93;
          x_96 = x_94;
          int x_185 = obj.numbers[x_95];
          x_91 = x_185;
          int x_186 = x_95;
          int x_189 = obj.numbers[x_96];
          obj.numbers[x_186] = x_189;
          obj.numbers[x_96] = x_91;
        }
      }
    }
    x_97 = (x_93 + 1);
    x_98 = x_106;
    int x_201 = obj.numbers[x_97];
    x_90 = x_201;
    int x_202 = x_97;
    int x_205 = obj.numbers[x_98];
    obj.numbers[x_202] = x_205;
    obj.numbers[x_98] = x_90;
    x_99 = (x_93 + 1);
    x_104 = x_99;
    if (((x_104 - 1) > x_100)) {
      int x_220 = (x_102 + 1);
      x_102 = x_220;
      x_103[x_220] = x_100;
      int x_224 = (x_102 + 1);
      x_102 = x_224;
      x_103[x_224] = (x_104 - 1);
    }
    if (((x_104 + 1) < x_101)) {
      int x_235 = (x_102 + 1);
      x_102 = x_235;
      x_103[x_235] = (x_104 + 1);
      int x_240 = (x_102 + 1);
      x_102 = x_240;
      x_103[x_240] = x_101;
    }
  }
  vec4 x_243 = x_GLF_FragCoord;
  vec2 x_246 = x_34.resolution;
  uv = (vec2(x_243.x, x_243.y) / x_246);
  color = vec3(1.0f, 2.0f, 3.0f);
  int x_249 = obj.numbers[0];
  float x_252 = color.x;
  color.x = (x_252 + float(x_249));
  float x_256 = uv.x;
  if ((x_256 > 0.25f)) {
    int x_261 = obj.numbers[1];
    float x_264 = color.x;
    color.x = (x_264 + float(x_261));
  }
  float x_268 = uv.x;
  if ((x_268 > 0.5f)) {
    int x_273 = obj.numbers[2];
    float x_276 = color.y;
    color.y = (x_276 + float(x_273));
  }
  float x_280 = uv.x;
  if ((x_280 > 0.75f)) {
    int x_285 = obj.numbers[3];
    float x_288 = color.z;
    color.z = (x_288 + float(x_285));
  }
  int x_292 = obj.numbers[4];
  float x_295 = color.y;
  color.y = (x_295 + float(x_292));
  float x_299 = uv.y;
  if ((x_299 > 0.25f)) {
    int x_304 = obj.numbers[5];
    float x_307 = color.x;
    color.x = (x_307 + float(x_304));
  }
  float x_311 = uv.y;
  if ((x_311 > 0.5f)) {
    int x_316 = obj.numbers[6];
    float x_319 = color.y;
    color.y = (x_319 + float(x_316));
  }
  float x_323 = uv.y;
  if ((x_323 > 0.75f)) {
    int x_328 = obj.numbers[7];
    float x_331 = color.z;
    color.z = (x_331 + float(x_328));
  }
  int x_335 = obj.numbers[8];
  float x_338 = color.z;
  color.z = (x_338 + float(x_335));
  float x_342 = uv.x;
  float x_344 = uv.y;
  if ((abs((x_342 - x_344)) < 0.25f)) {
    int x_351 = obj.numbers[9];
    float x_354 = color.x;
    color.x = (x_354 + float(x_351));
  }
  vec3 x_358 = normalize(color);
  frag_color = vec4(x_358.x, x_358.y, x_358.z, 1.0f);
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


