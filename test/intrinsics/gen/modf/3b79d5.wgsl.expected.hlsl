SKIP: FAILED


fn modf_3b79d5() {
  var arg_1 : vec3<f32>;
  var res : vec3<f32> = modf(vec3<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  modf_3b79d5();
}

[[stage(fragment)]]
fn fragment_main() {
  modf_3b79d5();
}

[[stage(compute)]]
fn compute_main() {
  modf_3b79d5();
}

Failed to generate: error: Unknown builtin method: modf
