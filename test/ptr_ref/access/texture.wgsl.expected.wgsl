[[group(0), binding(0)]] var t : texture_2d<f32>;

[[stage(compute)]]
fn main() {
  let p = &(t);
  let dims = textureDimensions(*(p));
}
