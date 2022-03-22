type Arr = array<u32, 1u>;

type Arr_1 = array<u32, 2u>;

type Arr_2 = array<i32, 1u>;

type Arr_3 = array<i32, 2u>;

var<private> x_1 : Arr;

fn main_1() {
  let x_3 : u32 = x_1[0];
  return;
}

@stage(fragment)
fn main(@builtin(sample_mask) x_1_param : u32) {
  x_1[0] = x_1_param;
  main_1();
}
