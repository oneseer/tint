var<workgroup> arg_1 : vec2<i32>;

fn frexp_a3f940() {
  var res : vec2<f32> = frexp(vec2<f32>(), &(arg_1));
}

[[stage(vertex)]]
fn vertex_main() -> [[builtin(position)]] vec4<f32> {
  frexp_a3f940();
  return vec4<f32>();
}

[[stage(fragment)]]
fn fragment_main() {
  frexp_a3f940();
}

[[stage(compute)]]
fn compute_main() {
  frexp_a3f940();
}
