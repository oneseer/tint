fn dpdx_99edb1() {
  var res : vec2<f32> = dpdx(vec2<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdx_99edb1();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdx_99edb1();
}

[[stage(compute)]]
fn compute_main() {
  dpdx_99edb1();
}
