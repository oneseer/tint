fn dpdyCoarse_ae1873() {
  var res : vec3<f32> = dpdyCoarse(vec3<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdyCoarse_ae1873();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdyCoarse_ae1873();
}

[[stage(compute)]]
fn compute_main() {
  dpdyCoarse_ae1873();
}
