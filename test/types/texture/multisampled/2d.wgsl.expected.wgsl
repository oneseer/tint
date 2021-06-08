[[group(0), binding(0)]] var t_f : texture_multisampled_2d<f32>;

[[group(0), binding(1)]] var t_i : texture_multisampled_2d<i32>;

[[group(0), binding(2)]] var t_u : texture_multisampled_2d<u32>;

[[stage(compute)]]
fn main() {
  let f = t_f;
  let i = t_i;
  let u = t_u;
}
