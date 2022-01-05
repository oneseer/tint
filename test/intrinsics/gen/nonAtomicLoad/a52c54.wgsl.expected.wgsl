var<workgroup> arg_0 : atomic<i32>;

fn nonAtomicLoad_a52c54() {
  var res : i32 = nonAtomicLoad(&(arg_0));
}

[[stage(compute), workgroup_size(1)]]
fn compute_main() {
  nonAtomicLoad_a52c54();
}
