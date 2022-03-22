type Arr = array<u32, 1u>;

type Arr_1 = array<u32, 2u>;

type Arr_2 = array<i32, 1u>;

type Arr_3 = array<i32, 2u>;

var<private> x_1 : Arr;

fn main_1() {
  x_1[0] = 0u;
  return;
}

struct main_out {
  @builtin(sample_mask)
  x_1_1 : u32;
}

@stage(fragment)
fn main() -> main_out {
  main_1();
  return main_out(x_1[0]);
}
