SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 resolution;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_20;
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);

bool collision_vf2_vf4_(inout vec2 pos, inout vec4 quad) {
  float x_110 = pos.x;
  float x_112 = quad.x;
  if ((x_110 < x_112)) {
    return false;
  }
  float x_117 = pos.y;
  float x_119 = quad.y;
  if ((x_117 < x_119)) {
    return false;
  }
  float x_124 = pos.x;
  float x_126 = quad.x;
  float x_128 = quad.z;
  if ((x_124 > (x_126 + x_128))) {
    return false;
  }
  float x_134 = pos.y;
  float x_136 = quad.y;
  float x_138 = quad.w;
  if ((x_134 > (x_136 + x_138))) {
    return false;
  }
  return true;
}

vec4 match_vf2_(inout vec2 pos_1) {
  vec4 res = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  float x_144 = 0.0f;
  float x_145 = 0.0f;
  int i = 0;
  vec2 param = vec2(0.0f, 0.0f);
  vec4 param_1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 indexable[8] = vec4[8](vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  vec4 indexable_1[8] = vec4[8](vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  vec4 indexable_2[8] = vec4[8](vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  vec4 indexable_3[16] = vec4[16](vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
  float x_147 = tint_symbol.x;
  if ((x_147 < 0.0f)) {
    x_144 = -1.0f;
  } else {
    float x_153 = tint_symbol.x;
    if ((x_153 >= 0.0f)) {
      float x_159 = tint_symbol.x;
      x_145 = ((x_159 >= 0.0f) ? 0.5f : 1.0f);
    } else {
      x_145 = 1.0f;
    }
    x_144 = min(x_145, 0.5f);
  }
  res = vec4(clamp(0.5f, 0.5f, x_144), 0.5f, 1.0f, 1.0f);
  i = 0;
  {
    for(; (i < 8); i = (i + 1)) {
      int x_174 = i;
      vec2 x_175 = pos_1;
      param = x_175;
      vec4 tint_symbol_5[8] = vec4[8](vec4(4.0f, 4.0f, 20.0f, 4.0f), vec4(4.0f, 4.0f, 4.0f, 20.0f), vec4(4.0f, 20.0f, 20.0f, 4.0f), vec4(20.0f, 4.0f, 4.0f, 8.0f), vec4(8.0f, 6.0f, 4.0f, 2.0f), vec4(2.0f, 12.0f, 2.0f, 4.0f), vec4(16.0f, 2.0f, 4.0f, 4.0f), vec4(12.0f, 22.0f, 4.0f, 4.0f));
      indexable = tint_symbol_5;
      vec4 x_177 = indexable[x_174];
      param_1 = x_177;
      bool x_178 = collision_vf2_vf4_(param, param_1);
      if (x_178) {
        int x_181 = i;
        vec4 tint_symbol_6[8] = vec4[8](vec4(4.0f, 4.0f, 20.0f, 4.0f), vec4(4.0f, 4.0f, 4.0f, 20.0f), vec4(4.0f, 20.0f, 20.0f, 4.0f), vec4(20.0f, 4.0f, 4.0f, 8.0f), vec4(8.0f, 6.0f, 4.0f, 2.0f), vec4(2.0f, 12.0f, 2.0f, 4.0f), vec4(16.0f, 2.0f, 4.0f, 4.0f), vec4(12.0f, 22.0f, 4.0f, 4.0f));
        indexable_1 = tint_symbol_6;
        float x_183 = indexable_1[x_181].x;
        int x_185 = i;
        vec4 tint_symbol_7[8] = vec4[8](vec4(4.0f, 4.0f, 20.0f, 4.0f), vec4(4.0f, 4.0f, 4.0f, 20.0f), vec4(4.0f, 20.0f, 20.0f, 4.0f), vec4(20.0f, 4.0f, 4.0f, 8.0f), vec4(8.0f, 6.0f, 4.0f, 2.0f), vec4(2.0f, 12.0f, 2.0f, 4.0f), vec4(16.0f, 2.0f, 4.0f, 4.0f), vec4(12.0f, 22.0f, 4.0f, 4.0f));
        indexable_2 = tint_symbol_7;
        float x_187 = indexable_2[x_185].y;
        int x_190 = i;
        vec4 tint_symbol_8[16] = vec4[16](vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(0.5f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 0.5f, 0.0f, 1.0f), vec4(0.5f, 0.5f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 0.5f, 1.0f), vec4(0.5f, 0.0f, 0.5f, 1.0f), vec4(0.0f, 0.5f, 0.5f, 1.0f), vec4(0.5f, 0.5f, 0.5f, 1.0f), vec4(0.0f, 0.0f, 0.0f, 1.0f), vec4(1.0f, 0.0f, 0.0f, 1.0f), vec4(0.0f, 1.0f, 0.0f, 1.0f), vec4(1.0f, 1.0f, 0.0f, 1.0f), vec4(0.0f, 0.0f, 1.0f, 1.0f), vec4(1.0f, 0.0f, 1.0f, 1.0f), vec4(0.0f, 1.0f, 1.0f, 1.0f), vec4(1.0f, 1.0f, 1.0f, 1.0f));
        indexable_3 = tint_symbol_8;
        vec4 x_196 = indexable_3[((((int(x_183) * int(x_187)) + (x_190 * 9)) + 11) % 16)];
        res = x_196;
      }
    }
  }
  return res;
}

void main_1() {
  vec2 lin = vec2(0.0f, 0.0f);
  vec2 param_2 = vec2(0.0f, 0.0f);
  vec4 x_98 = tint_symbol;
  vec2 x_101 = x_20.resolution;
  lin = (vec2(x_98.x, x_98.y) / x_101);
  lin = floor((lin * 32.0f));
  param_2 = lin;
  vec4 x_107 = match_vf2_(param_2);
  x_GLF_color = x_107;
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
  main_out tint_symbol_9 = main_out(x_GLF_color);
  return tint_symbol_9;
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
ERROR: 0:117: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:117: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



