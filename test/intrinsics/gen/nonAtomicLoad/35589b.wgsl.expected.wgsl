struct SB_RW {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb_rw : SB_RW;

fn nonAtomicLoad_35589b() {
  var res : i32 = nonAtomicLoad(&(sb_rw.arg_0));
}

[[stage(fragment)]]
fn fragment_main() {
  nonAtomicLoad_35589b();
}

[[stage(compute), workgroup_size(1)]]
fn compute_main() {
  nonAtomicLoad_35589b();
}
