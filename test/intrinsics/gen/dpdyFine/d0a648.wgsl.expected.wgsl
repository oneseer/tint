fn dpdyFine_d0a648() {
  var res : vec4<f32> = dpdyFine(vec4<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdyFine_d0a648();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdyFine_d0a648();
}

[[stage(compute)]]
fn compute_main() {
  dpdyFine_d0a648();
}
