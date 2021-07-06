[[block]]
struct Uniforms {
  NAN : f32;
  [[size(12)]]
  padding : u32;
  aShape : vec3<i32>;
  [[size(4)]]
  padding_1 : u32;
  bShape : vec3<i32>;
  [[size(4)]]
  padding_2 : u32;
  outShape : vec3<i32>;
  [[size(4)]]
  padding_3 : u32;
  outShapeStrides : vec2<i32>;
};

type RTArr = [[stride(4)]] array<f32>;

type RTArr_1 = [[stride(4)]] array<f32>;

[[block]]
struct ssbOut {
  result : RTArr_1;
};

type RTArr_2 = [[stride(4)]] array<f32>;

[[block]]
struct ssbA {
  A : RTArr_1;
};

[[block]]
struct ssbB {
  B : RTArr_1;
};

var<private> dimAOuter_1 : i32;

[[group(0), binding(3)]] var<uniform> x_48 : Uniforms;

var<private> dimInner_1 : i32;

var<private> dimBOuter_1 : i32;

[[group(0), binding(0)]] var<storage, read_write> x_54 : ssbOut;

var<private> gl_LocalInvocationID : vec3<u32>;

var<private> gl_GlobalInvocationID : vec3<u32>;

var<workgroup> mm_Asub : array<array<f32, 8>, 8>;

var<workgroup> mm_Bsub : array<array<f32, 8>, 8>;

[[group(0), binding(1)]] var<storage, read> x_165 : ssbA;

var<private> batch : i32;

[[group(0), binding(2)]] var<storage, read> x_185 : ssbB;

fn coordsInBounds_vi2_vi2_(coord : ptr<function, vec2<i32>>, shape : ptr<function, vec2<i32>>) -> bool {
  var x_87 : bool;
  var x_88_phi : bool;
  let x_76 : vec2<i32> = *(coord);
  let x_81 : bool = all((x_76 >= vec2<i32>(0, 0)));
  x_88_phi = x_81;
  if (x_81) {
    let x_84 : vec2<i32> = *(coord);
    let x_85 : vec2<i32> = *(shape);
    x_87 = all((x_84 < x_85));
    x_88_phi = x_87;
  }
  let x_88 : bool = x_88_phi;
  return x_88;
}

fn mm_readA_i1_i1_(row : ptr<function, i32>, col : ptr<function, i32>) -> f32 {
  var batchASize : i32;
  var param_10 : vec2<i32>;
  var param_11 : vec2<i32>;
  var x_428 : f32;
  let x_415 : i32 = x_48.aShape.y;
  let x_417 : i32 = x_48.aShape.z;
  batchASize = (x_415 * x_417);
  let x_419 : i32 = *(row);
  let x_420 : i32 = *(col);
  let x_422 : i32 = dimAOuter_1;
  let x_423 : i32 = dimInner_1;
  param_10 = vec2<i32>(x_419, x_420);
  param_11 = vec2<i32>(x_422, x_423);
  let x_427 : bool = coordsInBounds_vi2_vi2_(&(param_10), &(param_11));
  if (x_427) {
    let x_436 : i32 = batch;
    let x_437 : i32 = batchASize;
    let x_439 : i32 = *(row);
    let x_440 : i32 = dimInner_1;
    let x_443 : i32 = *(col);
    let x_446 : f32 = x_165.A[(((x_436 * x_437) + (x_439 * x_440)) + x_443)];
    x_428 = x_446;
  } else {
    x_428 = 0.0;
  }
  let x_448 : f32 = x_428;
  return x_448;
}

fn mm_readB_i1_i1_(row_1 : ptr<function, i32>, col_1 : ptr<function, i32>) -> f32 {
  var batchBSize : i32;
  var param_12 : vec2<i32>;
  var param_13 : vec2<i32>;
  var x_466 : f32;
  let x_453 : i32 = x_48.bShape.y;
  let x_455 : i32 = x_48.bShape.z;
  batchBSize = (x_453 * x_455);
  let x_457 : i32 = *(row_1);
  let x_458 : i32 = *(col_1);
  let x_460 : i32 = dimInner_1;
  let x_461 : i32 = dimBOuter_1;
  param_12 = vec2<i32>(x_457, x_458);
  param_13 = vec2<i32>(x_460, x_461);
  let x_465 : bool = coordsInBounds_vi2_vi2_(&(param_12), &(param_13));
  if (x_465) {
    let x_473 : i32 = batch;
    let x_474 : i32 = batchBSize;
    let x_476 : i32 = *(row_1);
    let x_477 : i32 = dimBOuter_1;
    let x_480 : i32 = *(col_1);
    let x_483 : f32 = x_185.B[(((x_473 * x_474) + (x_476 * x_477)) + x_480)];
    x_466 = x_483;
  } else {
    x_466 = 0.0;
  }
  let x_485 : f32 = x_466;
  return x_485;
}

fn getOutputFlatIndex_vi3_(coords : ptr<function, vec3<i32>>) -> i32 {
  let x_99 : vec3<i32> = *(coords);
  let x_105 : i32 = x_48.outShapeStrides.x;
  let x_107 : i32 = x_48.outShapeStrides.y;
  return i32(dot(vec3<f32>(x_99), vec3<f32>(vec3<i32>(x_105, x_107, 1))));
}

fn setOutput_i1_f1_(flatIndex : ptr<function, i32>, value : ptr<function, f32>) {
  let x_95 : i32 = *(flatIndex);
  let x_96 : f32 = *(value);
  x_54.result[x_95] = x_96;
  return;
}

fn setOutput_i1_i1_i1_f1_(d0 : ptr<function, i32>, d1 : ptr<function, i32>, d2 : ptr<function, i32>, value_1 : ptr<function, f32>) {
  var flatIndex_1 : i32;
  var param : vec3<i32>;
  var param_1 : i32;
  var param_2 : f32;
  let x_115 : i32 = *(d0);
  let x_116 : i32 = *(d1);
  let x_117 : i32 = *(d2);
  param = vec3<i32>(x_115, x_116, x_117);
  let x_120 : i32 = getOutputFlatIndex_vi3_(&(param));
  flatIndex_1 = x_120;
  let x_122 : i32 = flatIndex_1;
  param_1 = x_122;
  let x_124 : f32 = *(value_1);
  param_2 = x_124;
  setOutput_i1_f1_(&(param_1), &(param_2));
  return;
}

fn mm_write_i1_i1_f1_(row_2 : ptr<function, i32>, col_2 : ptr<function, i32>, value_2 : ptr<function, f32>) {
  var outCoord : vec3<i32>;
  var param_14 : i32;
  var param_15 : i32;
  var param_16 : i32;
  var param_17 : f32;
  let x_489 : i32 = batch;
  let x_490 : i32 = *(row_2);
  let x_491 : i32 = *(col_2);
  outCoord = vec3<i32>(x_489, x_490, x_491);
  let x_494 : i32 = batch;
  param_14 = x_494;
  let x_496 : i32 = *(row_2);
  param_15 = x_496;
  let x_498 : i32 = *(col_2);
  param_16 = x_498;
  let x_500 : f32 = *(value_2);
  param_17 = x_500;
  setOutput_i1_i1_i1_f1_(&(param_14), &(param_15), &(param_16), &(param_17));
  return;
}

fn mm_matMul_i1_i1_i1_(dimAOuter : ptr<function, i32>, dimInner : ptr<function, i32>, dimBOuter : ptr<function, i32>) {
  var tileRow : i32;
  var tileCol : i32;
  var globalRow : i32;
  var globalCol : i32;
  var numTiles : i32;
  var innerRow : i32;
  var innerCol : i32;
  var acc : array<array<f32, 1>, 1>;
  var tileColA : i32;
  var tileRowB : i32;
  var t : i32;
  var innerRow_1 : i32;
  var innerCol_1 : i32;
  var inputRow : i32;
  var inputCol : i32;
  var param_3 : i32;
  var param_4 : i32;
  var innerRow_2 : i32;
  var innerCol_2 : i32;
  var inputRow_1 : i32;
  var inputCol_1 : i32;
  var param_5 : i32;
  var param_6 : i32;
  var k : i32;
  var inner : i32;
  var BCached : array<f32, 1>;
  var innerRow_3 : i32;
  var ACached : f32;
  var innerCol_3 : i32;
  var innerRow_4 : i32;
  var innerCol_4 : i32;
  var param_7 : i32;
  var param_8 : i32;
  var param_9 : f32;
  let x_132 : u32 = gl_LocalInvocationID.y;
  tileRow = (bitcast<i32>(x_132) * 1);
  let x_137 : u32 = gl_LocalInvocationID.x;
  tileCol = (bitcast<i32>(x_137) * 1);
  let x_143 : u32 = gl_GlobalInvocationID.y;
  globalRow = (bitcast<i32>(x_143) * 1);
  let x_148 : u32 = gl_GlobalInvocationID.x;
  globalCol = (bitcast<i32>(x_148) * 1);
  let x_152 : i32 = *(dimInner);
  numTiles = (((x_152 - 1) / 8) + 1);
  innerRow = 0;
  loop {
    let x_163 : i32 = innerRow;
    if ((x_163 < 1)) {
    } else {
      break;
    }
    innerCol = 0;
    loop {
      let x_171 : i32 = innerCol;
      if ((x_171 < 1)) {
      } else {
        break;
      }
      let x_177 : i32 = innerRow;
      let x_178 : i32 = innerCol;
      acc[x_177][x_178] = 0.0;

      continuing {
        let x_181 : i32 = innerCol;
        innerCol = (x_181 + 1);
      }
    }

    continuing {
      let x_183 : i32 = innerRow;
      innerRow = (x_183 + 1);
    }
  }
  let x_187 : u32 = gl_LocalInvocationID.x;
  tileColA = (bitcast<i32>(x_187) * 1);
  let x_192 : u32 = gl_LocalInvocationID.y;
  tileRowB = (bitcast<i32>(x_192) * 1);
  t = 0;
  loop {
    let x_201 : i32 = t;
    let x_202 : i32 = numTiles;
    if ((x_201 < x_202)) {
    } else {
      break;
    }
    innerRow_1 = 0;
    loop {
      let x_210 : i32 = innerRow_1;
      if ((x_210 < 1)) {
      } else {
        break;
      }
      innerCol_1 = 0;
      loop {
        let x_218 : i32 = innerCol_1;
        if ((x_218 < 1)) {
        } else {
          break;
        }
        let x_221 : i32 = tileRow;
        let x_222 : i32 = innerRow_1;
        inputRow = (x_221 + x_222);
        let x_225 : i32 = tileColA;
        let x_226 : i32 = innerCol_1;
        inputCol = (x_225 + x_226);
        let x_233 : i32 = inputRow;
        let x_234 : i32 = inputCol;
        let x_235 : i32 = globalRow;
        let x_236 : i32 = innerRow_1;
        let x_238 : i32 = t;
        let x_240 : i32 = inputCol;
        param_3 = (x_235 + x_236);
        param_4 = ((x_238 * 8) + x_240);
        let x_244 : f32 = mm_readA_i1_i1_(&(param_3), &(param_4));
        mm_Asub[x_233][x_234] = x_244;

        continuing {
          let x_247 : i32 = innerCol_1;
          innerCol_1 = (x_247 + 1);
        }
      }

      continuing {
        let x_249 : i32 = innerRow_1;
        innerRow_1 = (x_249 + 1);
      }
    }
    innerRow_2 = 0;
    loop {
      let x_257 : i32 = innerRow_2;
      if ((x_257 < 1)) {
      } else {
        break;
      }
      innerCol_2 = 0;
      loop {
        let x_265 : i32 = innerCol_2;
        if ((x_265 < 1)) {
        } else {
          break;
        }
        let x_268 : i32 = tileRowB;
        let x_269 : i32 = innerRow_2;
        inputRow_1 = (x_268 + x_269);
        let x_272 : i32 = tileCol;
        let x_273 : i32 = innerCol_2;
        inputCol_1 = (x_272 + x_273);
        let x_276 : i32 = inputRow_1;
        let x_277 : i32 = inputCol_1;
        let x_278 : i32 = t;
        let x_280 : i32 = inputRow_1;
        let x_282 : i32 = globalCol;
        let x_283 : i32 = innerCol_2;
        param_5 = ((x_278 * 8) + x_280);
        param_6 = (x_282 + x_283);
        let x_287 : f32 = mm_readB_i1_i1_(&(param_5), &(param_6));
        mm_Bsub[x_276][x_277] = x_287;

        continuing {
          let x_289 : i32 = innerCol_2;
          innerCol_2 = (x_289 + 1);
        }
      }

      continuing {
        let x_291 : i32 = innerRow_2;
        innerRow_2 = (x_291 + 1);
      }
    }
    workgroupBarrier();
    k = 0;
    loop {
      let x_300 : i32 = k;
      if ((x_300 < 8)) {
      } else {
        break;
      }
      inner = 0;
      loop {
        let x_308 : i32 = inner;
        if ((x_308 < 1)) {
        } else {
          break;
        }
        let x_312 : i32 = inner;
        let x_313 : i32 = k;
        let x_314 : i32 = tileCol;
        let x_315 : i32 = inner;
        let x_318 : f32 = mm_Bsub[x_313][(x_314 + x_315)];
        BCached[x_312] = x_318;

        continuing {
          let x_320 : i32 = inner;
          inner = (x_320 + 1);
        }
      }
      innerRow_3 = 0;
      loop {
        let x_328 : i32 = innerRow_3;
        if ((x_328 < 1)) {
        } else {
          break;
        }
        let x_331 : i32 = tileRow;
        let x_332 : i32 = innerRow_3;
        let x_334 : i32 = k;
        let x_336 : f32 = mm_Asub[(x_331 + x_332)][x_334];
        ACached = x_336;
        innerCol_3 = 0;
        loop {
          let x_343 : i32 = innerCol_3;
          if ((x_343 < 1)) {
          } else {
            break;
          }
          let x_345 : i32 = innerRow_3;
          let x_346 : i32 = innerCol_3;
          let x_347 : f32 = ACached;
          let x_348 : i32 = innerCol_3;
          let x_350 : f32 = BCached[x_348];
          let x_353 : f32 = acc[x_345][x_346];
          acc[x_345][x_346] = (x_353 + (x_347 * x_350));

          continuing {
            let x_356 : i32 = innerCol_3;
            innerCol_3 = (x_356 + 1);
          }
        }

        continuing {
          let x_358 : i32 = innerRow_3;
          innerRow_3 = (x_358 + 1);
        }
      }

      continuing {
        let x_360 : i32 = k;
        k = (x_360 + 1);
      }
    }
    workgroupBarrier();

    continuing {
      let x_362 : i32 = t;
      t = (x_362 + 1);
    }
  }
  innerRow_4 = 0;
  loop {
    let x_370 : i32 = innerRow_4;
    if ((x_370 < 1)) {
    } else {
      break;
    }
    innerCol_4 = 0;
    loop {
      var x_391 : bool;
      var x_392_phi : bool;
      let x_378 : i32 = innerCol_4;
      if ((x_378 < 1)) {
      } else {
        break;
      }
      let x_380 : i32 = globalCol;
      let x_381 : i32 = innerCol_4;
      let x_383 : i32 = *(dimBOuter);
      let x_384 : bool = ((x_380 + x_381) < x_383);
      x_392_phi = x_384;
      if (x_384) {
        let x_387 : i32 = globalRow;
        let x_388 : i32 = innerRow_4;
        let x_390 : i32 = *(dimAOuter);
        x_391 = ((x_387 + x_388) < x_390);
        x_392_phi = x_391;
      }
      let x_392 : bool = x_392_phi;
      if (x_392) {
        let x_395 : i32 = globalRow;
        let x_396 : i32 = innerRow_4;
        let x_398 : i32 = globalCol;
        let x_399 : i32 = innerCol_4;
        let x_401 : i32 = innerRow_4;
        let x_402 : i32 = innerCol_4;
        param_7 = (x_395 + x_396);
        param_8 = (x_398 + x_399);
        let x_407 : f32 = acc[x_401][x_402];
        param_9 = x_407;
        mm_write_i1_i1_f1_(&(param_7), &(param_8), &(param_9));
      }

      continuing {
        let x_409 : i32 = innerCol_4;
        innerCol_4 = (x_409 + 1);
      }
    }

    continuing {
      let x_411 : i32 = innerRow_4;
      innerRow_4 = (x_411 + 1);
    }
  }
  return;
}

fn main_1() {
  var param_18 : i32;
  var param_19 : i32;
  var param_20 : i32;
  let x_67 : i32 = x_48.aShape.y;
  dimAOuter_1 = x_67;
  let x_71 : i32 = x_48.aShape.z;
  dimInner_1 = x_71;
  let x_75 : i32 = x_48.bShape.z;
  dimBOuter_1 = x_75;
  let x_503 : u32 = gl_GlobalInvocationID.z;
  batch = bitcast<i32>(x_503);
  let x_506 : i32 = dimAOuter_1;
  param_18 = x_506;
  let x_508 : i32 = dimInner_1;
  param_19 = x_508;
  let x_510 : i32 = dimBOuter_1;
  param_20 = x_510;
  mm_matMul_i1_i1_i1_(&(param_18), &(param_19), &(param_20));
  return;
}

[[stage(compute), workgroup_size(8, 8, 1)]]
fn main([[builtin(local_invocation_id)]] gl_LocalInvocationID_param : vec3<u32>, [[builtin(global_invocation_id)]] gl_GlobalInvocationID_param : vec3<u32>) {
  gl_LocalInvocationID = gl_LocalInvocationID_param;
  gl_GlobalInvocationID = gl_GlobalInvocationID_param;
  main_1();
}
