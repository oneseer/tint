[[group(1), binding(0)]] var arg_0 : texture_storage_2d_array<rgba16sint, read>;

fn textureNumLayers_e15642() {
  var res : i32 = textureNumLayers(arg_0);
}

[[stage(vertex)]]
fn vertex_main() {
  textureNumLayers_e15642();
}

[[stage(fragment)]]
fn fragment_main() {
  textureNumLayers_e15642();
}

[[stage(compute)]]
fn compute_main() {
  textureNumLayers_e15642();
}
