SKIP: FAILED

intrinsics/gen/frexp/841515.wgsl:29:24 error: no matching call to frexp(vec4<f32>, ptr<workgroup, vec4<u32>, read_write>)

2 candidate functions:
  frexp(vecN<f32>, ptr<S, vecN<i32>, A>) -> vecN<f32>  where: S is function, private or workgroup
  frexp(f32, ptr<S, i32, A>) -> f32  where: S is function, private or workgroup

  var res: vec4<f32> = frexp(vec4<f32>(), &arg_1);
                       ^^^^^

