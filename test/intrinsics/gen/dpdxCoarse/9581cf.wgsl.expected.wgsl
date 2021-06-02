fn dpdxCoarse_9581cf() {
  var res : vec2<f32> = dpdxCoarse(vec2<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdxCoarse_9581cf();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdxCoarse_9581cf();
}

[[stage(compute)]]
fn compute_main() {
  dpdxCoarse_9581cf();
}
