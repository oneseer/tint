[[group(1), binding(0)]] var arg_0 : texture_storage_1d<rgba16sint, write>;

fn textureStore_5a2f8f() {
  textureStore(arg_0, 1, vec4<i32>());
}

[[stage(vertex)]]
fn vertex_main() {
  textureStore_5a2f8f();
}

[[stage(fragment)]]
fn fragment_main() {
  textureStore_5a2f8f();
}

[[stage(compute)]]
fn compute_main() {
  textureStore_5a2f8f();
}
