struct S {
  i : i32;
};

var<private> V : S;

fn main_1() {
  V.i = 5;
  return;
}

[[stage(compute), workgroup_size(1u, 1u, 1u)]]
fn main() {
  main_1();
}
