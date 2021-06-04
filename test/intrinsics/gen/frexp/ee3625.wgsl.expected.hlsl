SKIP: FAILED


fn frexp_ee3625() {
  var arg_1 : vec2<u32>;
  var res : vec2<f32> = frexp(vec2<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() {
  frexp_ee3625();
}

[[stage(fragment)]]
fn fragment_main() {
  frexp_ee3625();
}

[[stage(compute)]]
fn compute_main() {
  frexp_ee3625();
}

Failed to generate: error: Unknown builtin method: frexp
