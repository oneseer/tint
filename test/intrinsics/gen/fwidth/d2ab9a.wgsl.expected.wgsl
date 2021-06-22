fn fwidth_d2ab9a() {
  var res : vec4<f32> = fwidth(vec4<f32>());
}

[[stage(vertex)]]
fn vertex_main() -> [[builtin(position)]] vec4<f32> {
  fwidth_d2ab9a();
  return vec4<f32>();
}

[[stage(fragment)]]
fn fragment_main() {
  fwidth_d2ab9a();
}

[[stage(compute), workgroup_size(1)]]
fn compute_main() {
  fwidth_d2ab9a();
}
