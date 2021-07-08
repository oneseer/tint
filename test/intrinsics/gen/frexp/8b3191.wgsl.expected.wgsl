SKIP: FAILED

intrinsics/gen/frexp/8b3191.wgsl:29:18 error: no matching call to frexp(f32, ptr<workgroup, u32, read_write>)

2 candidate functions:
  frexp(f32, ptr<S, i32, A>) -> f32  where: S is function, private or workgroup
  frexp(vecN<f32>, ptr<S, vecN<i32>, A>) -> vecN<f32>  where: S is function, private or workgroup

  var res: f32 = frexp(1.0, &arg_1);
                 ^^^^^

