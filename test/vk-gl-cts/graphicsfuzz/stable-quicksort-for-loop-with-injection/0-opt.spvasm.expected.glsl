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

void swap_i1_i1_(inout int i, inout int j) {
  int temp = 0;
  int x_239 = i;
  int x_241 = obj.numbers[x_239];
  temp = x_241;
  int x_242 = i;
  int x_243 = j;
  int x_245 = obj.numbers[x_243];
  obj.numbers[x_242] = x_245;
  int x_247 = j;
  obj.numbers[x_247] = temp;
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
  int x_251 = h;
  int x_253 = obj.numbers[x_251];
  pivot = x_253;
  int x_254 = l;
  i_1 = (x_254 - 1);
  int x_256 = l;
  j_1 = x_256;
  while (true) {
    int x_261 = j_1;
    int x_262 = h;
    if ((x_261 <= (x_262 - 1))) {
    } else {
      break;
    }
    int x_268 = obj.numbers[j_1];
    if ((x_268 <= pivot)) {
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
  int x_282 = h;
  param_3 = x_282;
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
  int x_288 = (top + 1);
  top = x_288;
  stack[x_288] = l_1;
  int x_292 = (top + 1);
  top = x_292;
  stack[x_292] = h_1;
  while (true) {
    if ((top >= 0)) {
    } else {
      break;
    }
    int x_302 = top;
    top = (x_302 - 1);
    int x_305 = stack[x_302];
    h_1 = x_305;
    int x_306 = top;
    top = (x_306 - 1);
    int x_309 = stack[x_306];
    l_1 = x_309;
    param_4 = l_1;
    param_5 = h_1;
    int x_312 = performPartition_i1_i1_(param_4, param_5);
    p = x_312;
    if (((p - 1) > l_1)) {
      int x_320 = (top + 1);
      top = x_320;
      stack[x_320] = l_1;
      int x_324 = (top + 1);
      top = x_324;
      stack[x_324] = (p - 1);
    }
    if (((p + 1) < h_1)) {
      int x_335 = (top + 1);
      top = x_335;
      stack[x_335] = (p + 1);
      int x_340 = (top + 1);
      top = x_340;
      stack[x_340] = h_1;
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
      int x_104 = i_2;
      int x_107 = obj.numbers[i_2];
      int x_110 = obj.numbers[i_2];
      obj.numbers[x_104] = (x_107 * x_110);
    }
  }
  quicksort_();
  vec4 x_116 = x_GLF_FragCoord;
  vec2 x_119 = x_34.resolution;
  uv = (vec2(x_116.x, x_116.y) / x_119);
  color = vec3(1.0f, 2.0f, 3.0f);
  int x_122 = obj.numbers[0];
  float x_125 = color.x;
  color.x = (x_125 + float(x_122));
  float x_129 = uv.x;
  if ((x_129 > 0.25f)) {
    int x_134 = obj.numbers[1];
    float x_137 = color.x;
    color.x = (x_137 + float(x_134));
  }
  float x_141 = uv.x;
  if ((x_141 > 0.5f)) {
    int x_146 = obj.numbers[2];
    float x_149 = color.y;
    color.y = (x_149 + float(x_146));
  }
  float x_153 = uv.x;
  if ((x_153 > 0.75f)) {
    int x_158 = obj.numbers[3];
    float x_161 = color.z;
    color.z = (x_161 + float(x_158));
  }
  int x_165 = obj.numbers[4];
  float x_168 = color.y;
  color.y = (x_168 + float(x_165));
  float x_172 = uv.y;
  if ((x_172 > 0.25f)) {
    int x_177 = obj.numbers[5];
    float x_180 = color.x;
    color.x = (x_180 + float(x_177));
  }
  float x_184 = uv.y;
  if ((x_184 > 0.5f)) {
    int x_189 = obj.numbers[6];
    float x_192 = color.y;
    color.y = (x_192 + float(x_189));
  }
  float x_196 = uv.y;
  if ((x_196 > 0.75f)) {
    int x_201 = obj.numbers[7];
    float x_204 = color.z;
    color.z = (x_204 + float(x_201));
  }
  int x_208 = obj.numbers[8];
  float x_211 = color.z;
  color.z = (x_211 + float(x_208));
  float x_215 = uv.x;
  float x_217 = uv.y;
  if ((abs((x_215 - x_217)) < 0.25f)) {
    int x_224 = obj.numbers[9];
    float x_227 = color.x;
    color.x = (x_227 + float(x_224));
  }
  vec3 x_231 = normalize(color);
  frag_color = vec4(x_231.x, x_231.y, x_231.z, 1.0f);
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


