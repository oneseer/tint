fn dpdyFine_1fb7ab() {
  var res : vec3<f32> = dpdyFine(vec3<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdyFine_1fb7ab();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdyFine_1fb7ab();
}

[[stage(compute)]]
fn compute_main() {
  dpdyFine_1fb7ab();
}
