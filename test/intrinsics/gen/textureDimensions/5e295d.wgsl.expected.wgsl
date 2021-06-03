[[group(1), binding(0)]] var arg_0 : texture_storage_2d_array<rgba16uint, write>;

fn textureDimensions_5e295d() {
  var res : vec2<i32> = textureDimensions(arg_0);
}

[[stage(vertex)]]
fn vertex_main() {
  textureDimensions_5e295d();
}

[[stage(fragment)]]
fn fragment_main() {
  textureDimensions_5e295d();
}

[[stage(compute)]]
fn compute_main() {
  textureDimensions_5e295d();
}
