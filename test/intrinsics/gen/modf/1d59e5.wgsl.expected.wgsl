var<workgroup> arg_1 : vec4<f32>;

fn modf_1d59e5() {
  var res : vec4<f32> = modf(vec4<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() -> [[builtin(position)]] vec4<f32> {
  modf_1d59e5();
  return vec4<f32>();
}

[[stage(fragment)]]
fn fragment_main() {
  modf_1d59e5();
}

[[stage(compute)]]
fn compute_main() {
  modf_1d59e5();
}
