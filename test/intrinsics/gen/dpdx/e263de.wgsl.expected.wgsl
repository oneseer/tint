fn dpdx_e263de() {
  var res : f32 = dpdx(1.0);
}

[[stage(vertex)]]
fn vertex_main() {
  dpdx_e263de();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdx_e263de();
}

[[stage(compute)]]
fn compute_main() {
  dpdx_e263de();
}
