struct Array {
  data : array<atomic<u32>>;
};

[[group(0), binding(0)]] var<storage, read_write> in : Array;

[[group(0), binding(1)]] var<storage, read_write> out : Array;

fn load(i : u32) -> u32 {
  let word = atomicLoad(&(in.data[(i / 4u)]));
  return ((word >> ((i % 4u) * 8u)) & 255u);
}

fn store(i : u32, value : u32) {
  let prev = nonAtomicLoad(&(out.data[(i / 4u)]));
  let shift = ((i % 4u) * 8u);
  let mask = ((prev ^ (value << shift)) & (255u << shift));
  atomicXor(&(out.data[(i / 4u)]), mask);
}

[[stage(compute), workgroup_size(100)]]
fn run([[builtin(global_invocation_id)]] gid : vec3<u32>) {
  let i = gid.x;
  store(i, (load(i) + 1u));
}
