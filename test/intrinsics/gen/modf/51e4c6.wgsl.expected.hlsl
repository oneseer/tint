SKIP: FAILED


fn modf_51e4c6() {
  var arg_1 : vec2<f32>;
  var res : vec2<f32> = modf(vec2<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  modf_51e4c6();
}

[[stage(fragment)]]
fn fragment_main() {
  modf_51e4c6();
}

[[stage(compute)]]
fn compute_main() {
  modf_51e4c6();
}

Failed to generate: error: Unknown builtin method: modf
