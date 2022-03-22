type Arr = array<u32, 2u>;

struct S {
  field0 : u32;
  field1 : f32;
  field2 : Arr;
}

@group(0) @binding(0) var<storage, read_write> x_1 : S;

fn main_1() {
  return;
}

@stage(fragment)
fn main() {
  main_1();
}
