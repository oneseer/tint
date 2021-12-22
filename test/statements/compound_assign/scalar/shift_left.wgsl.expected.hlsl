[numthreads(1, 1, 1)]
void unused_entry_point() {
  return;
}

RWByteAddressBuffer v : register(u0, space0);

void tint_symbol(RWByteAddressBuffer buffer, uint offset, uint rhs) {
  buffer.Store(offset, asuint((asint(buffer.Load(offset)) << rhs)));
}

void foo() {
  tint_symbol(v, 0u, 2u);
}
