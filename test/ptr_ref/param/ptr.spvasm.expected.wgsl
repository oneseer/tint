fn fn_with_ptr_arg(p : ptr<function, i32>) -> i32 {
  let x_8 : i32 = *(p);
  return x_8;
}

[[stage(compute)]]
fn main() {
  var i : i32 = 0;
  var r : i32 = 0;
  i = 123;
  let x_17 : i32 = fn_with_ptr_arg(i);
  r = x_17;
  return;
}
