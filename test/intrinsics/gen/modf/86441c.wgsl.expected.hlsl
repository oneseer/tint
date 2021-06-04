SKIP: FAILED


fn modf_86441c() {
  var arg_1 : vec2<f32>;
  var res : vec2<f32> = modf(vec2<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  modf_86441c();
}

[[stage(fragment)]]
fn fragment_main() {
  modf_86441c();
}

[[stage(compute)]]
fn compute_main() {
  modf_86441c();
}

Failed to generate: error: Unknown builtin method: modf
