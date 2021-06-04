SKIP: FAILED


fn frexp_b9e4de() {
  var arg_1 : vec3<i32>;
  var res : vec3<f32> = frexp(vec3<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  frexp_b9e4de();
}

[[stage(fragment)]]
fn fragment_main() {
  frexp_b9e4de();
}

[[stage(compute)]]
fn compute_main() {
  frexp_b9e4de();
}

Failed to generate: error: Unknown builtin method: frexp
