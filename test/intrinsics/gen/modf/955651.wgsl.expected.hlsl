SKIP: FAILED


fn modf_955651() {
  var arg_1 : vec3<f32>;
  var res : vec3<f32> = modf(vec3<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  modf_955651();
}

[[stage(fragment)]]
fn fragment_main() {
  modf_955651();
}

[[stage(compute)]]
fn compute_main() {
  modf_955651();
}

Failed to generate: error: Unknown builtin method: modf
