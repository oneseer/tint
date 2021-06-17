struct S {
  i : i32;
};

fn main_1() {
  var V : S;
  V.i = 5;
  return;
}

[[stage(compute), workgroup_size(1u, 1u, 1u)]]
fn main() {
  main_1();
}
