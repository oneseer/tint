#version 310 es
precision mediump float;

struct QuicksortObject {
  int numbers[10];
};
struct buf0 {
  vec2 injectionSwitch;
};
struct buf1 {
  vec2 resolution;
};

QuicksortObject obj = QuicksortObject(int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
vec4 x_GLF_FragCoord = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 x_GLF_pos = vec4(0.0f, 0.0f, 0.0f, 0.0f);
layout (binding = 0) uniform buf0_1 {
  vec2 injectionSwitch;
} x_33;
layout (binding = 1) uniform buf1_1 {
  vec2 resolution;
} x_36;
vec4 frag_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void swap_i1_i1_(inout int i, inout int j) {
  int temp = 0;
  int x_250 = i;
  int x_252 = obj.numbers[x_250];
  temp = x_252;
  int x_253 = i;
  int x_254 = j;
  int x_256 = obj.numbers[x_254];
  obj.numbers[x_253] = x_256;
  int x_258 = j;
  obj.numbers[x_258] = temp;
  return;
}

int performPartition_i1_i1_(inout int l, inout int h) {
  int pivot = 0;
  int i_1 = 0;
  int j_1 = 0;
  int param = 0;
  int param_1 = 0;
  int param_2 = 0;
  int param_3 = 0;
  int x_262 = h;
  int x_264 = obj.numbers[x_262];
  pivot = x_264;
  int x_265 = l;
  i_1 = (x_265 - 1);
  int x_267 = l;
  j_1 = x_267;
  while (true) {
    int x_272 = j_1;
    int x_273 = h;
    if ((x_272 <= (x_273 - 1))) {
    } else {
      break;
    }
    int x_279 = obj.numbers[j_1];
    if ((x_279 <= pivot)) {
      i_1 = (i_1 + 1);
      param = i_1;
      param_1 = j_1;
      swap_i1_i1_(param, param_1);
    }
    {
      j_1 = (j_1 + 1);
    }
  }
  param_2 = (i_1 + 1);
  int x_293 = h;
  param_3 = x_293;
  swap_i1_i1_(param_2, param_3);
  return (i_1 + 1);
}

void quicksort_() {
  int l_1 = 0;
  int h_1 = 0;
  int top = 0;
  int stack[10] = int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
  int p = 0;
  int param_4 = 0;
  int param_5 = 0;
  l_1 = 0;
  h_1 = 9;
  top = -1;
  int x_299 = (top + 1);
  top = x_299;
  stack[x_299] = l_1;
  int x_303 = (top + 1);
  top = x_303;
  stack[x_303] = h_1;
  while (true) {
    if ((top >= 0)) {
    } else {
      break;
    }
    int x_313 = top;
    top = (x_313 - 1);
    int x_316 = stack[x_313];
    h_1 = x_316;
    int x_317 = top;
    top = (x_317 - 1);
    int x_320 = stack[x_317];
    l_1 = x_320;
    param_4 = l_1;
    param_5 = h_1;
    int x_323 = performPartition_i1_i1_(param_4, param_5);
    p = x_323;
    if (((p - 1) > l_1)) {
      int x_331 = (top + 1);
      top = x_331;
      stack[x_331] = l_1;
      int x_335 = (top + 1);
      top = x_335;
      stack[x_335] = (p - 1);
    }
    if (((p + 1) < h_1)) {
      int x_346 = (top + 1);
      top = x_346;
      stack[x_346] = (p + 1);
      int x_351 = (top + 1);
      top = x_351;
      stack[x_351] = h_1;
    }
  }
  return;
}

void main_1() {
  int i_2 = 0;
  vec2 uv = vec2(0.0f, 0.0f);
  vec3 color = vec3(0.0f, 0.0f, 0.0f);
  x_GLF_FragCoord = ((x_GLF_pos + vec4(1.0f, 1.0f, 0.0f, 0.0f)) * vec4(128.0f, 128.0f, 1.0f, 1.0f));
  i_2 = 0;
  {
    for(; (i_2 < 10); i_2 = (i_2 + 1)) {
      obj.numbers[i_2] = (10 - i_2);
      float x_109 = x_33.injectionSwitch.x;
      float x_111 = x_33.injectionSwitch.y;
      if ((x_109 > x_111)) {
        break;
      }
      int x_115 = i_2;
      int x_118 = obj.numbers[i_2];
      int x_121 = obj.numbers[i_2];
      obj.numbers[x_115] = (x_118 * x_121);
    }
  }
  quicksort_();
  vec4 x_127 = x_GLF_FragCoord;
  vec2 x_130 = x_36.resolution;
  uv = (vec2(x_127.x, x_127.y) / x_130);
  color = vec3(1.0f, 2.0f, 3.0f);
  int x_133 = obj.numbers[0];
  float x_136 = color.x;
  color.x = (x_136 + float(x_133));
  float x_140 = uv.x;
  if ((x_140 > 0.25f)) {
    int x_145 = obj.numbers[1];
    float x_148 = color.x;
    color.x = (x_148 + float(x_145));
  }
  float x_152 = uv.x;
  if ((x_152 > 0.5f)) {
    int x_157 = obj.numbers[2];
    float x_160 = color.y;
    color.y = (x_160 + float(x_157));
  }
  float x_164 = uv.x;
  if ((x_164 > 0.75f)) {
    int x_169 = obj.numbers[3];
    float x_172 = color.z;
    color.z = (x_172 + float(x_169));
  }
  int x_176 = obj.numbers[4];
  float x_179 = color.y;
  color.y = (x_179 + float(x_176));
  float x_183 = uv.y;
  if ((x_183 > 0.25f)) {
    int x_188 = obj.numbers[5];
    float x_191 = color.x;
    color.x = (x_191 + float(x_188));
  }
  float x_195 = uv.y;
  if ((x_195 > 0.5f)) {
    int x_200 = obj.numbers[6];
    float x_203 = color.y;
    color.y = (x_203 + float(x_200));
  }
  float x_207 = uv.y;
  if ((x_207 > 0.75f)) {
    int x_212 = obj.numbers[7];
    float x_215 = color.z;
    color.z = (x_215 + float(x_212));
  }
  int x_219 = obj.numbers[8];
  float x_222 = color.z;
  color.z = (x_222 + float(x_219));
  float x_226 = uv.x;
  float x_228 = uv.y;
  if ((abs((x_226 - x_228)) < 0.25f)) {
    int x_235 = obj.numbers[9];
    float x_238 = color.x;
    color.x = (x_238 + float(x_235));
  }
  vec3 x_242 = normalize(color);
  frag_color = vec4(x_242.x, x_242.y, x_242.z, 1.0f);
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


