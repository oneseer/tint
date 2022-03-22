type RTArr = array<u32>;

struct S {
  field0 : u32;
  field1 : RTArr;
}

@group(0) @binding(0) var<storage, read_write> myvar : S;

fn main_1() {
  myvar.field0 = 0u;
  myvar.field1[1u] = 0u;
  return;
}

@stage(fragment)
fn main() {
  main_1();
}
