fn dpdy_feb40f() {
  var res : vec3<f32> = dpdy(vec3<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdy_feb40f();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdy_feb40f();
}

[[stage(compute)]]
fn compute_main() {
  dpdy_feb40f();
}
