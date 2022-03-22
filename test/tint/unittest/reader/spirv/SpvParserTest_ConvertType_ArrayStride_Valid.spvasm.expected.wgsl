struct strided_arr {
  @size(8)
  el : u32;
}

type Arr = array<strided_arr, 5u>;

fn x_100_1() {
  return;
}

@stage(fragment)
fn x_100() {
  x_100_1();
}
