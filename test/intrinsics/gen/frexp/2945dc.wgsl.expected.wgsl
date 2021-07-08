SKIP: FAILED

intrinsics/gen/frexp/2945dc.wgsl:29:24 error: no matching call to frexp(vec2<f32>, ptr<function, vec2<u32>, read_write>)

2 candidate functions:
  frexp(vecN<f32>, ptr<S, vecN<i32>, A>) -> vecN<f32>  where: S is function, private or workgroup
  frexp(f32, ptr<S, i32, A>) -> f32  where: S is function, private or workgroup

  var res: vec2<f32> = frexp(vec2<f32>(), &arg_1);
                       ^^^^^

