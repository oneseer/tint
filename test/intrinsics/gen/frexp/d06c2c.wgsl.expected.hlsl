SKIP: FAILED


fn frexp_d06c2c() {
  var arg_1 : vec2<i32>;
  var res : vec2<f32> = frexp(vec2<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  frexp_d06c2c();
}

[[stage(fragment)]]
fn fragment_main() {
  frexp_d06c2c();
}

[[stage(compute)]]
fn compute_main() {
  frexp_d06c2c();
}

Failed to generate: error: Unknown builtin method: frexp
