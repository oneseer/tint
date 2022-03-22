struct strided_arr {
  @size(64)
  el : u32;
}

type RTArr = array<strided_arr>;

fn x_100_1() {
  return;
}

@stage(fragment)
fn x_100() {
  x_100_1();
}
