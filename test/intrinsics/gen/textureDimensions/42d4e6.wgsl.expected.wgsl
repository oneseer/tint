[[group(1), binding(0)]] var arg_0 : texture_storage_1d<rgba8unorm, write>;

fn textureDimensions_42d4e6() {
  var res : i32 = textureDimensions(arg_0);
}

[[stage(vertex)]]
fn vertex_main() {
  textureDimensions_42d4e6();
}

[[stage(fragment)]]
fn fragment_main() {
  textureDimensions_42d4e6();
}

[[stage(compute)]]
fn compute_main() {
  textureDimensions_42d4e6();
}
