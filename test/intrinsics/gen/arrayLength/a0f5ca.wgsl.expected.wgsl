[[block]]
struct SB {
  arg_0 : array<f32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn arrayLength_a0f5ca() {
  var res : u32 = arrayLength(&(sb.arg_0));
}

[[stage(vertex)]]
fn vertex_main() -> [[builtin(position)]] vec4<f32> {
  arrayLength_a0f5ca();
  return vec4<f32>();
}

[[stage(fragment)]]
fn fragment_main() {
  arrayLength_a0f5ca();
}

[[stage(compute)]]
fn compute_main() {
  arrayLength_a0f5ca();
}
