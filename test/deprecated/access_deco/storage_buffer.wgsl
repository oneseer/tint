
[[block]]
struct SB {
  a : f32;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

[[stage(compute)]]
fn main() {
  var x : f32 = sb.a;
}
