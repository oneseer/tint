struct strided_arr {
  @size(64)
  el : vec2<f32>;
}

struct S {
  field0 : array<strided_arr, 3u>;
}

@group(0) @binding(0) var<storage, read_write> myvar : S;

fn main_1() {
  return;
}

@stage(fragment)
fn main() {
  main_1();
}
