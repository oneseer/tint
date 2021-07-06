[[block]]
struct Uniforms {
  NAN : f32;
  [[size(4)]]
  padding : u32;
  aShape : vec2<i32>;
  bShape : vec2<i32>;
  outShape : vec2<i32>;
  outShapeStrides : i32;
  size : i32;
};

type RTArr = [[stride(4)]] array<f32>;

type RTArr_1 = [[stride(4)]] array<f32>;

[[block]]
struct ssbOut {
  result : RTArr_1;
};

[[block]]
struct ssbA {
  A : RTArr_1;
};

type RTArr_2 = [[stride(4)]] array<i32>;

[[block]]
struct ssbB {
  B : RTArr_2;
};

[[group(0), binding(3)]] var<uniform> x_30 : Uniforms;

[[group(0), binding(0)]] var<storage, read_write> x_35 : ssbOut;

[[group(0), binding(1)]] var<storage, read> x_39 : ssbA;

[[group(0), binding(2)]] var<storage, read> x_42 : ssbB;

var<private> gl_GlobalInvocationID : vec3<u32>;

fn getCoordsFromFlatIndex_i1_(index : ptr<function, i32>) -> vec2<i32> {
  var d0 : i32;
  var d1 : i32;
  let x_38 : i32 = *(index);
  let x_45 : i32 = x_30.outShapeStrides;
  d0 = (x_38 / x_45);
  let x_48 : i32 = *(index);
  let x_49 : i32 = d0;
  let x_51 : i32 = x_30.outShapeStrides;
  d1 = (x_48 - (x_49 * x_51));
  let x_54 : i32 = d0;
  let x_55 : i32 = d1;
  return vec2<i32>(x_54, x_55);
}

fn getOutputFlatIndex_vi2_(coords : ptr<function, vec2<i32>>) -> i32 {
  let x_68 : vec2<i32> = *(coords);
  let x_72 : i32 = x_30.outShapeStrides;
  return i32(dot(vec2<f32>(x_68), vec2<f32>(vec2<i32>(x_72, 1))));
}

fn getAAtOutCoords_vi2_(coords_1 : ptr<function, vec2<i32>>) -> f32 {
  var param : vec2<i32>;
  let x_85 : vec2<i32> = *(coords_1);
  param = x_85;
  let x_86 : i32 = getOutputFlatIndex_vi2_(&(param));
  let x_88 : f32 = x_39.A[x_86];
  return x_88;
}

fn getBAtOutCoords_vi2_(coords_2 : ptr<function, vec2<i32>>) -> f32 {
  var param_1 : vec2<i32>;
  let x_96 : vec2<i32> = *(coords_2);
  param_1 = x_96;
  let x_97 : i32 = getOutputFlatIndex_vi2_(&(param_1));
  let x_99 : i32 = x_42.B[x_97];
  return f32(x_99);
}

fn binaryOperation_f1_f1_(a : ptr<function, f32>, b : ptr<function, f32>) -> f32 {
  var x_130 : f32;
  var x_112 : bool;
  var x_113_phi : bool;
  let x_104 : f32 = *(a);
  let x_106 : bool = (x_104 < 0.0);
  x_113_phi = x_106;
  if (x_106) {
    let x_109 : f32 = *(b);
    let x_111 : f32 = *(b);
    x_112 = (floor(x_109) < x_111);
    x_113_phi = x_112;
  }
  let x_113 : bool = x_113_phi;
  if (x_113) {
    let x_117 : f32 = x_30.NAN;
    return x_117;
  }
  let x_119 : f32 = *(b);
  if ((x_119 == 0.0)) {
    return 1.0;
  }
  let x_125 : f32 = *(b);
  if (!((round((x_125 % 2.0)) == 1.0))) {
    let x_133 : f32 = *(a);
    let x_135 : f32 = *(b);
    x_130 = pow(abs(x_133), x_135);
  } else {
    let x_138 : f32 = *(a);
    let x_140 : f32 = *(a);
    let x_142 : f32 = *(b);
    x_130 = (sign(x_138) * pow(abs(x_140), x_142));
  }
  let x_145 : f32 = x_130;
  return x_145;
}

fn setOutput_i1_f1_(flatIndex : ptr<function, i32>, value : ptr<function, f32>) {
  let x_64 : i32 = *(flatIndex);
  let x_65 : f32 = *(value);
  x_35.result[x_64] = x_65;
  return;
}

fn main_1() {
  var index_1 : i32;
  var i : i32;
  var flatIndex_1 : i32;
  var coords_3 : vec2<i32>;
  var param_2 : i32;
  var a_1 : f32;
  var param_3 : vec2<i32>;
  var b_1 : f32;
  var param_4 : vec2<i32>;
  var param_5 : f32;
  var param_6 : f32;
  var param_7 : i32;
  var param_8 : f32;
  let x_156 : u32 = gl_GlobalInvocationID.x;
  index_1 = bitcast<i32>(x_156);
  i = 0;
  loop {
    let x_164 : i32 = i;
    if ((x_164 < 2)) {
    } else {
      break;
    }
    let x_168 : i32 = index_1;
    let x_170 : i32 = i;
    flatIndex_1 = ((x_168 * 2) + x_170);
    let x_172 : i32 = flatIndex_1;
    let x_175 : i32 = x_30.size;
    if ((x_172 < x_175)) {
      let x_181 : i32 = flatIndex_1;
      param_2 = x_181;
      let x_182 : vec2<i32> = getCoordsFromFlatIndex_i1_(&(param_2));
      coords_3 = x_182;
      let x_185 : vec2<i32> = coords_3;
      param_3 = x_185;
      let x_186 : f32 = getAAtOutCoords_vi2_(&(param_3));
      a_1 = x_186;
      let x_189 : vec2<i32> = coords_3;
      param_4 = x_189;
      let x_190 : f32 = getBAtOutCoords_vi2_(&(param_4));
      b_1 = x_190;
      let x_192 : f32 = a_1;
      param_5 = x_192;
      let x_194 : f32 = b_1;
      param_6 = x_194;
      let x_195 : f32 = binaryOperation_f1_f1_(&(param_5), &(param_6));
      let x_197 : i32 = flatIndex_1;
      param_7 = x_197;
      param_8 = x_195;
      setOutput_i1_f1_(&(param_7), &(param_8));
    }

    continuing {
      let x_200 : i32 = i;
      i = (x_200 + 1);
    }
  }
  return;
}

[[stage(compute), workgroup_size(128, 1, 1)]]
fn main([[builtin(global_invocation_id)]] gl_GlobalInvocationID_param : vec3<u32>) {
  gl_GlobalInvocationID = gl_GlobalInvocationID_param;
  main_1();
}
