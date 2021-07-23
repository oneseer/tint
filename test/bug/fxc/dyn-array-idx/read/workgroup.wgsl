[[block]]
struct UBO {
  dynamic_idx: i32;
};
[[group(0), binding(0)]] var<uniform> ubo: UBO;
struct S {
  data: array<u32, 4>;
};
var<workgroup> s : S;
fn f() {
  let x = s.data[ubo.dynamic_idx];
}
