struct S {
  i : i32;
};

[[stage(compute)]]
fn main() {
  var i : i32;
  var V : S;
  i = V.i;
  return;
}
