fn dpdy_7f8d84() {
  var res : f32 = dpdy(1.0);
}

[[stage(vertex)]]
fn vertex_main() {
  dpdy_7f8d84();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdy_7f8d84();
}

[[stage(compute)]]
fn compute_main() {
  dpdy_7f8d84();
}
