fn dpdxCoarse_c28641() {
  var res : vec4<f32> = dpdxCoarse(vec4<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdxCoarse_c28641();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdxCoarse_c28641();
}

[[stage(compute)]]
fn compute_main() {
  dpdxCoarse_c28641();
}
