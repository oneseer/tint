[[group(1), binding(0)]] var arg_0 : texture_storage_2d<rgba8sint, read>;

fn textureDimensions_d40b9e() {
  var res : vec2<i32> = textureDimensions(arg_0);
}

[[stage(vertex)]]
fn vertex_main() {
  textureDimensions_d40b9e();
}

[[stage(fragment)]]
fn fragment_main() {
  textureDimensions_d40b9e();
}

[[stage(compute)]]
fn compute_main() {
  textureDimensions_d40b9e();
}
