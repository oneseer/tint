fn dpdyCoarse_870a7e() {
  var res : f32 = dpdyCoarse(1.0);
}

[[stage(vertex)]]
fn vertex_main() {
  dpdyCoarse_870a7e();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdyCoarse_870a7e();
}

[[stage(compute)]]
fn compute_main() {
  dpdyCoarse_870a7e();
}
