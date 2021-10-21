SKIP: FAILED

#version 310 es
precision mediump float;

struct buf0 {
  vec2 resolution;
};

vec4 tint_symbol = vec4(0.0f, 0.0f, 0.0f, 0.0f);
uniform buf0 x_7;
int map[256] = int[256](0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
vec4 x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 0.0f);
mat2x4 x_60 = mat2x4(vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));

void main_1() {
  vec2 pos = vec2(0.0f, 0.0f);
  ivec2 ipos = ivec2(0, 0);
  int i = 0;
  ivec2 p = ivec2(0, 0);
  bool canwalk = false;
  int v = 0;
  int directions = 0;
  int j = 0;
  int d = 0;
  vec4 x_63 = tint_symbol;
  vec2 x_67 = x_7.resolution;
  int x_68 = -((256 - 14));
  pos = (vec2(x_63.x, x_63.y) / x_67);
  float x_71 = pos.x;
  float x_75 = pos.y;
  ipos = ivec2(int((x_71 * 16.0f)), int((x_75 * 16.0f)));
  i = 0;
  {
    for(; (i < 256); i = (i + 1)) {
      map[i] = 0;
    }
  }
  p = ivec2(0, 0);
  canwalk = true;
  v = 0;
  while (true) {
    bool x_110 = false;
    bool x_130 = false;
    bool x_150 = false;
    bool x_171 = false;
    bool x_111_phi = false;
    bool x_131_phi = false;
    bool x_151_phi = false;
    bool x_172_phi = false;
    v = (v + 1);
    directions = 0;
    int x_97 = p.x;
    bool x_98 = (x_97 > 0);
    x_111_phi = x_98;
    if (x_98) {
      int x_102 = p.x;
      int x_105 = p.y;
      int x_109 = map[((x_102 - 2) + (x_105 * 16))];
      x_110 = (x_109 == 0);
      x_111_phi = x_110;
    }
    if (x_111_phi) {
      directions = (directions + 1);
    }
    int x_117 = p.y;
    bool x_118 = (x_117 > 0);
    x_131_phi = x_118;
    if (x_118) {
      int x_122 = p.x;
      int x_124 = p.y;
      int x_129 = map[(x_122 + ((x_124 - 2) * 16))];
      x_130 = (x_129 == 0);
      x_131_phi = x_130;
    }
    if (x_131_phi) {
      directions = (directions + 1);
    }
    int x_137 = p.x;
    bool x_138 = (x_137 < 14);
    x_151_phi = x_138;
    if (x_138) {
      int x_142 = p.x;
      int x_145 = p.y;
      int x_149 = map[((x_142 + 2) + (x_145 * 16))];
      x_150 = (x_149 == 0);
      x_151_phi = x_150;
    }
    if (x_151_phi) {
      directions = (directions + 1);
    }
    int x_156 = (256 - x_68);
    int x_158 = p.y;
    bool x_159 = (x_158 < 14);
    x_172_phi = x_159;
    if (x_159) {
      int x_163 = p.x;
      int x_165 = p.y;
      int x_170 = map[(x_163 + ((x_165 + 2) * 16))];
      x_171 = (x_170 == 0);
      x_172_phi = x_171;
    }
    if (x_172_phi) {
      directions = (directions + 1);
    }
    bool x_237 = false;
    bool x_250 = false;
    bool x_289 = false;
    bool x_302 = false;
    bool x_341 = false;
    bool x_354 = false;
    bool x_393 = false;
    bool x_406 = false;
    bool x_238_phi = false;
    bool x_251_phi = false;
    bool x_290_phi = false;
    bool x_303_phi = false;
    bool x_342_phi = false;
    bool x_355_phi = false;
    bool x_394_phi = false;
    bool x_407_phi = false;
    if ((directions == 0)) {
      canwalk = false;
      i = 0;
      while (true) {
        int x_186 = i;
        if ((x_186 < 8)) {
        } else {
          break;
        }
        j = 0;
        int x_189 = (x_156 - x_186);
        x_60 = mat2x4(vec4(0.0f, 0.0f, 0.0f, 0.0f), vec4(0.0f, 0.0f, 0.0f, 0.0f));
        if (false) {
          {
            i = (i + 1);
          }
          continue;
        }
        {
          for(; (j < 8); j = (j + 1)) {
            int x_204 = map[((j * 2) + ((i * 2) * 16))];
            if ((x_204 == 0)) {
              p.x = (j * 2);
              p.y = (i * 2);
              canwalk = true;
            }
          }
        }
        {
          i = (i + 1);
        }
      }
      int x_219 = p.x;
      int x_221 = p.y;
      map[(x_219 + (x_221 * 16))] = 1;
    } else {
      d = (v % directions);
      v = (v + directions);
      bool x_232 = (d >= 0);
      x_238_phi = x_232;
      if (x_232) {
        int x_236 = p.x;
        x_237 = (x_236 > 0);
        x_238_phi = x_237;
      }
      bool x_238 = x_238_phi;
      x_251_phi = x_238;
      if (x_238) {
        int x_242 = p.x;
        int x_245 = p.y;
        int x_249 = map[((x_242 - 2) + (x_245 * 16))];
        x_250 = (x_249 == 0);
        x_251_phi = x_250;
      }
      if (x_251_phi) {
        d = (d - 1);
        int x_257 = p.x;
        int x_259 = p.y;
        map[(x_257 + (x_259 * 16))] = 1;
        int x_264 = p.x;
        int x_267 = p.y;
        map[((x_264 - 1) + (x_267 * 16))] = 1;
        int x_272 = p.x;
        int x_275 = p.y;
        map[((x_272 - 2) + (x_275 * 16))] = 1;
        int x_280 = p.x;
        p.x = (x_280 - 2);
      }
      bool x_284 = (d >= 0);
      x_290_phi = x_284;
      if (x_284) {
        int x_288 = p.y;
        x_289 = (x_288 > 0);
        x_290_phi = x_289;
      }
      bool x_290 = x_290_phi;
      x_303_phi = x_290;
      if (x_290) {
        int x_294 = p.x;
        int x_296 = p.y;
        int x_301 = map[(x_294 + ((x_296 - 2) * 16))];
        x_302 = (x_301 == 0);
        x_303_phi = x_302;
      }
      if (x_303_phi) {
        d = (d - 1);
        int x_309 = p.x;
        int x_311 = p.y;
        map[(x_309 + (x_311 * 16))] = 1;
        int x_316 = p.x;
        int x_318 = p.y;
        map[(x_316 + ((x_318 - 1) * 16))] = 1;
        int x_324 = p.x;
        int x_326 = p.y;
        map[(x_324 + ((x_326 - 2) * 16))] = 1;
        int x_332 = p.y;
        p.y = (x_332 - 2);
      }
      bool x_336 = (d >= 0);
      x_342_phi = x_336;
      if (x_336) {
        int x_340 = p.x;
        x_341 = (x_340 < 14);
        x_342_phi = x_341;
      }
      bool x_342 = x_342_phi;
      x_355_phi = x_342;
      if (x_342) {
        int x_346 = p.x;
        int x_349 = p.y;
        int x_353 = map[((x_346 + 2) + (x_349 * 16))];
        x_354 = (x_353 == 0);
        x_355_phi = x_354;
      }
      if (x_355_phi) {
        d = (d - 1);
        int x_361 = p.x;
        int x_363 = p.y;
        map[(x_361 + (x_363 * 16))] = 1;
        int x_368 = p.x;
        int x_371 = p.y;
        map[((x_368 + 1) + (x_371 * 16))] = 1;
        int x_376 = p.x;
        int x_379 = p.y;
        map[((x_376 + 2) + (x_379 * 16))] = 1;
        int x_384 = p.x;
        p.x = (x_384 + 2);
      }
      bool x_388 = (d >= 0);
      x_394_phi = x_388;
      if (x_388) {
        int x_392 = p.y;
        x_393 = (x_392 < 14);
        x_394_phi = x_393;
      }
      bool x_394 = x_394_phi;
      x_407_phi = x_394;
      if (x_394) {
        int x_398 = p.x;
        int x_400 = p.y;
        int x_405 = map[(x_398 + ((x_400 + 2) * 16))];
        x_406 = (x_405 == 0);
        x_407_phi = x_406;
      }
      if (x_407_phi) {
        d = (d - 1);
        int x_413 = p.x;
        int x_415 = p.y;
        map[(x_413 + (x_415 * 16))] = 1;
        int x_420 = p.x;
        int x_422 = p.y;
        map[(x_420 + ((x_422 + 1) * 16))] = 1;
        int x_428 = p.x;
        int x_430 = p.y;
        map[(x_428 + ((x_430 + 2) * 16))] = 1;
        int x_436 = p.y;
        p.y = (x_436 + 2);
      }
    }
    int x_440 = ipos.y;
    int x_443 = ipos.x;
    int x_446 = map[((x_440 * 16) + x_443)];
    if ((x_446 == 1)) {
      x_GLF_color = vec4(1.0f, 1.0f, 1.0f, 1.0f);
      return;
    }
    {
      if (canwalk) {
      } else {
        break;
      }
    }
  }
  x_GLF_color = vec4(0.0f, 0.0f, 0.0f, 1.0f);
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
ERROR: 0:307: 'gl_FragCoord_param' : identifiers starting with "gl_" are reserved 
ERROR: 0:307: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



