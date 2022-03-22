struct S {
  field0 : u32;
}

struct S_1 {
  field0 : u32;
}

type RTArr = array<S_1>;

type RTArr_1 = array<S_1>;

type RTArr_2 = array<S_1>;

fn x_100_1() {
  return;
}

@stage(fragment)
fn x_100() {
  x_100_1();
}
