SKIP: FAILED


fn frexp_e9b529() {
  var arg_1 : vec3<u32>;
  var res : vec3<f32> = frexp(vec3<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  frexp_e9b529();
}

[[stage(fragment)]]
fn fragment_main() {
  frexp_e9b529();
}

[[stage(compute)]]
fn compute_main() {
  frexp_e9b529();
}

Failed to generate: error: Unknown builtin method: frexp
