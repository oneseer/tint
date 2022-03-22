struct strided_arr {
  @size(16)
  el : u32;
}

type Arr = array<strided_arr, 2u>;

struct S {
  field0 : u32;
  field1 : f32;
  field2 : Arr;
}

fn main_1() {
  var x_200 : Arr = Arr(strided_arr(1u), strided_arr(2u));
  return;
}

@stage(fragment)
fn main() {
  main_1();
}
