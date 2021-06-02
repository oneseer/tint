fn dpdy_a8b56e() {
  var res : vec2<f32> = dpdy(vec2<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdy_a8b56e();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdy_a8b56e();
}

[[stage(compute)]]
fn compute_main() {
  dpdy_a8b56e();
}
