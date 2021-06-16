var<workgroup> arg_1 : vec2<f32>;

fn modf_a128ab() {
  var res : vec2<f32> = modf(vec2<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() -> [[builtin(position)]] vec4<f32> {
  modf_a128ab();
  return vec4<f32>();
}

[[stage(fragment)]]
fn fragment_main() {
  modf_a128ab();
}

[[stage(compute)]]
fn compute_main() {
  modf_a128ab();
}
