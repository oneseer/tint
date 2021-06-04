SKIP: FAILED


fn modf_353f7d() {
  var arg_1 : f32;
  var res : f32 = modf(1.0, &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  modf_353f7d();
}

[[stage(fragment)]]
fn fragment_main() {
  modf_353f7d();
}

[[stage(compute)]]
fn compute_main() {
  modf_353f7d();
}

Failed to generate: error: Unknown builtin method: modf
