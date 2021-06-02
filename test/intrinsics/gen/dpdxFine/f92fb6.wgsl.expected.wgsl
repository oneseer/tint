fn dpdxFine_f92fb6() {
  var res : vec3<f32> = dpdxFine(vec3<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdxFine_f92fb6();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdxFine_f92fb6();
}

[[stage(compute)]]
fn compute_main() {
  dpdxFine_f92fb6();
}
