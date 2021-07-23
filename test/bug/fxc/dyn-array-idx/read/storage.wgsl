[[block]]
struct UBO {
  dynamic_idx: i32;
};
[[group(0), binding(0)]] var<uniform> ubo: UBO;
[[block]]
struct SSBO {
  data: array<u32, 4>;
};
[[group(0), binding(1)]] var<storage, read_write> ssbo: SSBO;
fn f() {
  let x = ssbo.data[ubo.dynamic_idx];
}
