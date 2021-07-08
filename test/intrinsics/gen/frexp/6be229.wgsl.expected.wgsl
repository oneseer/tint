SKIP: FAILED

intrinsics/gen/frexp/6be229.wgsl:29:24 error: no matching call to frexp(vec3<f32>, ptr<workgroup, vec3<u32>, read_write>)

2 candidate functions:
  frexp(vecN<f32>, ptr<S, vecN<i32>, A>) -> vecN<f32>  where: S is function, private or workgroup
  frexp(f32, ptr<S, i32, A>) -> f32  where: S is function, private or workgroup

  var res: vec3<f32> = frexp(vec3<f32>(), &arg_1);
                       ^^^^^

