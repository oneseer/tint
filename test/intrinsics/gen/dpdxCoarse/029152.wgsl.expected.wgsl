fn dpdxCoarse_029152() {
  var res : f32 = dpdxCoarse(1.0);
}

[[stage(vertex)]]
fn vertex_main() {
  dpdxCoarse_029152();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdxCoarse_029152();
}

[[stage(compute)]]
fn compute_main() {
  dpdxCoarse_029152();
}
