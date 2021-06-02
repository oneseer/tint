fn dpdx_0763f7() {
  var res : vec3<f32> = dpdx(vec3<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdx_0763f7();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdx_0763f7();
}

[[stage(compute)]]
fn compute_main() {
  dpdx_0763f7();
}
