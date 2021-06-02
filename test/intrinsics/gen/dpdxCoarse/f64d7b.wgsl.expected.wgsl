fn dpdxCoarse_f64d7b() {
  var res : vec3<f32> = dpdxCoarse(vec3<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdxCoarse_f64d7b();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdxCoarse_f64d7b();
}

[[stage(compute)]]
fn compute_main() {
  dpdxCoarse_f64d7b();
}
