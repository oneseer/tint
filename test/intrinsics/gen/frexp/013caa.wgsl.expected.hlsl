SKIP: FAILED


fn frexp_013caa() {
  var arg_1 : vec4<i32>;
  var res : vec4<f32> = frexp(vec4<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  frexp_013caa();
}

[[stage(fragment)]]
fn fragment_main() {
  frexp_013caa();
}

[[stage(compute)]]
fn compute_main() {
  frexp_013caa();
}

Failed to generate: error: Unknown builtin method: frexp
