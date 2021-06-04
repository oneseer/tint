SKIP: FAILED


fn frexp_b2f24a() {
  var arg_1 : u32;
  var res : f32 = frexp(1.0, &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  frexp_b2f24a();
}

[[stage(fragment)]]
fn fragment_main() {
  frexp_b2f24a();
}

[[stage(compute)]]
fn compute_main() {
  frexp_b2f24a();
}

Failed to generate: error: Unknown builtin method: frexp
