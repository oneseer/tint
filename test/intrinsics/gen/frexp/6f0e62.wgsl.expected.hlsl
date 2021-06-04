SKIP: FAILED


fn frexp_6f0e62() {
  var arg_1 : vec4<u32>;
  var res : vec4<f32> = frexp(vec4<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  frexp_6f0e62();
}

[[stage(fragment)]]
fn fragment_main() {
  frexp_6f0e62();
}

[[stage(compute)]]
fn compute_main() {
  frexp_6f0e62();
}

Failed to generate: error: Unknown builtin method: frexp
