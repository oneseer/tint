SKIP: FAILED


fn modf_a54eca() {
  var arg_1 : vec2<f32>;
  var res : vec2<f32> = modf(vec2<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  modf_a54eca();
}

[[stage(fragment)]]
fn fragment_main() {
  modf_a54eca();
}

[[stage(compute)]]
fn compute_main() {
  modf_a54eca();
}

Failed to generate: error: Unknown builtin method: modf
