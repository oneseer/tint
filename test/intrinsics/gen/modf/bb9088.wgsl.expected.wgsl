var<workgroup> arg_1 : vec3<f32>;

fn modf_bb9088() {
  var res : vec3<f32> = modf(vec3<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() -> [[builtin(position)]] vec4<f32> {
  modf_bb9088();
  return vec4<f32>();
}

[[stage(fragment)]]
fn fragment_main() {
  modf_bb9088();
}

[[stage(compute)]]
fn compute_main() {
  modf_bb9088();
}
