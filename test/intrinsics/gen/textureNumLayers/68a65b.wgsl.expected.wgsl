[[group(1), binding(0)]] var arg_0 : texture_storage_2d_array<rgba32float, write>;

fn textureNumLayers_68a65b() {
  var res : i32 = textureNumLayers(arg_0);
}

[[stage(vertex)]]
fn vertex_main() {
  textureNumLayers_68a65b();
}

[[stage(fragment)]]
fn fragment_main() {
  textureNumLayers_68a65b();
}

[[stage(compute)]]
fn compute_main() {
  textureNumLayers_68a65b();
}
