var<workgroup> arg_1 : vec4<i32>;

fn frexp_b87f4e() {
  var res : vec4<f32> = frexp(vec4<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() -> [[builtin(position)]] vec4<f32> {
  frexp_b87f4e();
  return vec4<f32>();
}

[[stage(fragment)]]
fn fragment_main() {
  frexp_b87f4e();
}

[[stage(compute)]]
fn compute_main() {
  frexp_b87f4e();
}
