SKIP: FAILED

#version 310 es
precision mediump float;

struct QuicksortObject {
  int numbers[10];
};
struct buf0 {
  vec2 resolution;
};

QuicksortObject obj = QuicksortObject(int[10](0, 0, 0, 0, 0, 0, 0, 0, 0, 0));
vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_32;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

void swap_i1_i1_(inout int i, inout int j, mat3 x_228) {
  int temp = 0;
  int x_230 = i;
  int x_232 = obj.numbers[x_230];
  temp = x_232;
  int x_233 = i;
  int x_234 = j;
  int x_236 = obj.numbers[x_234];
  obj.numbers[x_233] = x_236;
  int x_238 = j;
  obj.numbers[x_238] = temp;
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
  int x_242 = h;
  int x_244 = obj.numbers[x_242];
  pivot = x_244;
  int x_245 = l;
  i_1 = (x_245 - 1);
  int x_247 = l;
  j_1 = x_247;
  while (true) {
    int x_252 = j_1;
    int x_253 = h;
    if ((x_252 <= (x_253 - 1))) {
    } else {
      break;
    }
    int x_259 = obj.numbers[j_1];
    if ((x_259 <= pivot)) {
      i_1 = (i_1 + 1);
      param = i_1;
      param_1 = j_1;
      swap_i1_i1_(param, param_1, mat3(vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f)));
    }
    {
      j_1 = (j_1 + 1);
    }
  }
  i_1 = (i_1 + 1);
  param_2 = i_1;
  int x_274 = h;
  param_3 = x_274;
  swap_i1_i1_(param_2, param_3, mat3(vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f), vec3(0.0f, 0.0f, 0.0f)));
  return i_1;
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
  int x_279 = (top + 1);
  top = x_279;
  stack[x_279] = l_1;
  int x_283 = (top + 1);
  top = x_283;
  stack[x_283] = h_1;
  while (true) {
    if ((top >= 0)) {
    } else {
      break;
    }
    int x_293 = top;
    top = (x_293 - 1);
    int x_296 = stack[x_293];
    h_1 = x_296;
    int x_297 = top;
    top = (x_297 - 1);
    int x_300 = stack[x_297];
    l_1 = x_300;
    param_4 = l_1;
    param_5 = h_1;
    int x_303 = performPartition_i1_i1_(param_4, param_5);
    p = x_303;
    if (((p - 1) > l_1)) {
      int x_311 = (top + 1);
      top = x_311;
      stack[x_311] = l_1;
      int x_315 = (top + 1);
      top = x_315;
      stack[x_315] = (p - 1);
    }
    if (((p + 1) < h_1)) {
      int x_326 = (top + 1);
      top = x_326;
      stack[x_326] = (p + 1);
      int x_331 = (top + 1);
      top = x_331;
      stack[x_331] = h_1;
    }
  }
  return;
}

void main_1() {
  int i_2 = 0;
  vec2 uv = vec2(0.0f, 0.0f);
  vec3 color = vec3(0.0f, 0.0f, 0.0f);
  i_2 = 0;
  {
    for(; (i_2 < 10); i_2 = (i_2 + 1)) {
      obj.numbers[i_2] = (10 - i_2);
      int x_96 = i_2;
      int x_99 = obj.numbers[i_2];
      int x_102 = obj.numbers[i_2];
      obj.numbers[x_96] = (x_99 * x_102);
    }
  }
  quicksort_();
  vec4 x_108 = tint_symbol;
  vec2 x_111 = x_32.resolution;
  uv = (vec2(x_108.x, x_108.y) / x_111);
  color = vec3(1.0f, 2.0f, 3.0f);
  int x_114 = obj.numbers[0];
  float x_117 = color.x;
  color.x = (x_117 + float(x_114));
  float x_121 = uv.x;
  if ((x_121 > 0.25f)) {
    int x_126 = obj.numbers[1];
    float x_129 = color.x;
    color.x = (x_129 + float(x_126));
  }
  float x_133 = uv.x;
  if ((x_133 > 0.5f)) {
    int x_138 = obj.numbers[2];
    float x_141 = color.y;
    color.y = (x_141 + float(x_138));
  }
  float x_145 = uv.x;
  if ((x_145 > 0.75f)) {
    int x_150 = obj.numbers[3];
    float x_153 = color.z;
    color.z = (x_153 + float(x_150));
  }
  int x_157 = obj.numbers[4];
  float x_160 = color.y;
  color.y = (x_160 + float(x_157));
  float x_164 = uv.y;
  if ((x_164 > 0.25f)) {
    int x_169 = obj.numbers[5];
    float x_172 = color.x;
    color.x = (x_172 + float(x_169));
  }
  float x_176 = uv.y;
  if ((x_176 > 0.5f)) {
    int x_181 = obj.numbers[6];
    float x_184 = color.y;
    color.y = (x_184 + float(x_181));
  }
  float x_188 = uv.y;
  if ((x_188 > 0.75f)) {
    int x_193 = obj.numbers[7];
    float x_196 = color.z;
    color.z = (x_196 + float(x_193));
  }
  int x_200 = obj.numbers[8];
  float x_203 = color.z;
  color.z = (x_203 + float(x_200));
  float x_207 = uv.x;
  float x_209 = uv.y;
  if ((abs((x_207 - x_209)) < 0.25f)) {
    int x_216 = obj.numbers[9];
    float x_219 = color.x;
    color.x = (x_219 + float(x_216));
  }
  vec3 x_223 = normalize(color);
  x_GLF_color = vec4(x_223.x, x_223.y, x_223.z, 1.0f);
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
ERROR: 0:211: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:211: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



