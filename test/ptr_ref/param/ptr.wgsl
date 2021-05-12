fn fn_with_ptr_arg(p : ptr<function, i32>) -> i32 {
  return *p;
}

[[stage(compute)]]
fn main() {
  var i : i32 = 123;
  var r : i32 = fn_with_ptr_arg(&i);
}
