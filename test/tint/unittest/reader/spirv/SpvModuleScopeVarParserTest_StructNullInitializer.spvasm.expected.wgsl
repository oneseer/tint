struct S {
  field0 : u32;
  field1 : f32;
  field2 : array<u32, 2u>;
}

var<private> x_200 : S = S(0u, 0.0, array<u32, 2u>());

fn main_1() {
  return;
}

@stage(fragment)
fn main() {
  main_1();
}
