struct S {
  field0 : vec2<f32>;
  field1 : u32;
  field2 : i32;
}

struct S_1 {
  field0 : u32;
}

struct S_2 {
  field0 : u32;
}

fn main_1() {
  let x_2 : S_1 = S_1(10u);
  let x_3 : S_2 = S_2(10u);
  return;
}

@stage(compute) @workgroup_size(1, 1, 1)
fn main() {
  main_1();
}
