fn dpdyCoarse_445d24() {
  var res : vec4<f32> = dpdyCoarse(vec4<f32>());
}

[[stage(vertex)]]
fn vertex_main() {
  dpdyCoarse_445d24();
}

[[stage(fragment)]]
fn fragment_main() {
  dpdyCoarse_445d24();
}

[[stage(compute)]]
fn compute_main() {
  dpdyCoarse_445d24();
}
