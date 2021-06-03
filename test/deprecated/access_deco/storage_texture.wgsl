[[group(0), binding(0)]] var tex : texture_storage_2d<rgba32float, write>;

[[stage(compute)]]
fn main() {
  var x : vec2<i32> = textureDimensions(tex);
}
