fn dpdxFine_9631de() {
  var res : vec2<f32> = dpdxFine(vec2<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdxFine_9631de();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdxFine_9631de();
}

[[stage(compute)]]
fn compute_main() {
  dpdxFine_9631de();
}
