SKIP: FAILED


fn frexp_2945dc() {
  var arg_1 : vec2<u32>;
  var res : vec2<f32> = frexp(vec2<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  frexp_2945dc();
}

[[stage(fragment)]]
fn fragment_main() {
  frexp_2945dc();
}

[[stage(compute)]]
fn compute_main() {
  frexp_2945dc();
}

Failed to generate: error: Unknown builtin method: frexp
