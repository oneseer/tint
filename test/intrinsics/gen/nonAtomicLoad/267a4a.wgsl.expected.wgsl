var<workgroup> arg_0 : atomic<u32>;

fn nonAtomicLoad_267a4a() {
  var res : u32 = nonAtomicLoad(&(arg_0));
}

[[stage(compute), workgroup_size(1)]]
fn compute_main() {
  nonAtomicLoad_267a4a();
}
