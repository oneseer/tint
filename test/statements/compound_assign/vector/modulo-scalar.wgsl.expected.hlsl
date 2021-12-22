[numthreads(1, 1, 1)]
void unused_entry_point() {
  return;
}

RWByteAddressBuffer v : register(u0, space0);

void tint_symbol(RWByteAddressBuffer buffer, uint offset, int rhs) {
  buffer.Store4(offset, asuint((asint(buffer.Load4(offset)) % (rhs == 0 ? 1 : rhs))));
}

void foo() {
  tint_symbol(v, 0u, 2);
}
