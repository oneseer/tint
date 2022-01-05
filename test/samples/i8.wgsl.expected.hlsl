uint atomicLoad_1(RWByteAddressBuffer buffer, uint offset) {
  uint value = 0;
  buffer.InterlockedOr(offset, 0, value);
  return value;
}

uint atomicXor_1(RWByteAddressBuffer buffer, uint offset, uint value) {
  uint original_value = 0;
  buffer.InterlockedXor(offset, value, original_value);
  return original_value;
}

RWByteAddressBuffer tint_symbol : register(u0, space0);
RWByteAddressBuffer tint_symbol_1 : register(u1, space0);

uint load(uint i) {
  const uint word = atomicLoad_1(tint_symbol, (4u * (i / 4u)));
  return ((word >> ((i % 4u) * 8u)) & 255u);
}

void store(uint i, uint value) {
  const uint prev = tint_symbol_1.Load((4u * (i / 4u)));
  const uint shift = ((i % 4u) * 8u);
  const uint mask = ((prev ^ (value << shift)) & (255u << shift));
  atomicXor_1(tint_symbol_1, (4u * (i / 4u)), mask);
}

struct tint_symbol_3 {
  uint3 gid : SV_DispatchThreadID;
};

void run_inner(uint3 gid) {
  const uint i = gid.x;
  store(i, (load(i) + 1u));
}

[numthreads(100, 1, 1)]
void run(tint_symbol_3 tint_symbol_2) {
  run_inner(tint_symbol_2.gid);
  return;
}
