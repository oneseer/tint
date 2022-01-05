struct SB_RW {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb_rw : SB_RW;

fn nonAtomicLoad_75649c() {
  var res : u32 = nonAtomicLoad(&(sb_rw.arg_0));
}

[[stage(fragment)]]
fn fragment_main() {
  nonAtomicLoad_75649c();
}

[[stage(compute), workgroup_size(1)]]
fn compute_main() {
  nonAtomicLoad_75649c();
}
