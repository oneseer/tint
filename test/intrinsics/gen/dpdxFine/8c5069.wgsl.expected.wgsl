fn dpdxFine_8c5069() {
  var res : vec4<f32> = dpdxFine(vec4<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdxFine_8c5069();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdxFine_8c5069();
}

[[stage(compute)]]
fn compute_main() {
  dpdxFine_8c5069();
}
