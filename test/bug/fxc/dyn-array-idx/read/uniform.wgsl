[[block]]
struct UBO {
  dynamic_idx: i32;
};
[[group(0), binding(0)]] var<uniform> ubo: UBO;
[[block]]
struct S {
  data: [[stride(16)]] array<u32, 4>;
};
[[group(0), binding(0)]] var<uniform> s : S;
fn f() {
  let x = s.data[ubo.dynamic_idx];
}
