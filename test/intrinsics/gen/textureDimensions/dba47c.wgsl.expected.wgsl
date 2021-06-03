[[group(1), binding(0)]] var arg_0 : texture_storage_1d<rgba32uint, read>;

fn textureDimensions_dba47c() {
  var res : i32 = textureDimensions(arg_0);
}

[[stage(vertex)]]
fn vertex_main() {
  textureDimensions_dba47c();
}

[[stage(fragment)]]
fn fragment_main() {
  textureDimensions_dba47c();
}

[[stage(compute)]]
fn compute_main() {
  textureDimensions_dba47c();
}
