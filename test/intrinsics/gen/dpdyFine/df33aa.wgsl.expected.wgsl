fn dpdyFine_df33aa() {
  var res : vec2<f32> = dpdyFine(vec2<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdyFine_df33aa();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdyFine_df33aa();
}

[[stage(compute)]]
fn compute_main() {
  dpdyFine_df33aa();
}
