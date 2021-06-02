fn dpdy_699a05() {
  var res : vec4<f32> = dpdy(vec4<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdy_699a05();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdy_699a05();
}

[[stage(compute)]]
fn compute_main() {
  dpdy_699a05();
}
