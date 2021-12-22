[numthreads(1, 1, 1)]
void unused_entry_point() {
  return;
}

RWByteAddressBuffer v : register(u0, space0);

void tint_symbol(RWByteAddressBuffer buffer, uint offset, uint rhs) {
  buffer.Store(offset, asuint((asint(buffer.Load(offset)) << rhs)));
}

void tint_symbol_3(RWByteAddressBuffer buffer, uint offset, float4x4 rhs) {
  buffer.Store4(offset, asuint(mul(rhs, asfloat(buffer.Load4(offset)))));
}

float2x2 tint_symbol_8(RWByteAddressBuffer buffer, uint offset) {
  return float2x2(asfloat(buffer.Load2((offset + 0u))), asfloat(buffer.Load2((offset + 8u))));
}

void tint_symbol_10(RWByteAddressBuffer buffer, uint offset, float2x2 value) {
  buffer.Store2((offset + 0u), asuint(value[0u]));
  buffer.Store2((offset + 8u), asuint(value[1u]));
}

void tint_symbol_7(RWByteAddressBuffer buffer, uint offset, float rhs) {
  tint_symbol_10(buffer, offset, (tint_symbol_8(buffer, offset) * rhs));
}

void tint_symbol_12(RWByteAddressBuffer buffer, uint offset, float2x2 rhs) {
  tint_symbol_10(buffer, offset, mul(rhs, tint_symbol_8(buffer, offset)));
}

void tint_symbol_13(RWByteAddressBuffer buffer, uint offset, float rhs) {
  buffer.Store(offset, asuint((asfloat(buffer.Load(offset)) % rhs)));
}

void foo() {
  {
    [loop] for(tint_symbol(v, 0u, 2u); (asint(v.Load(0u)) < 100); tint_symbol(v, 0u, 3u)) {
    }
  }
  {
    [loop] for(tint_symbol_3(v, 16u, float4x4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f)); (asfloat(v.Load(16u)) < 100.0f); tint_symbol_3(v, 16u, float4x4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f))) {
    }
  }
  {
    [loop] for(tint_symbol_7(v, 32u, 2.0f); (asfloat(v.Load((32u + (8u * uint(0))))) < 100.0f); tint_symbol_7(v, 32u, 2.0f)) {
    }
  }
  {
    [loop] for(tint_symbol_12(v, 32u, tint_symbol_8(v, 32u)); (asfloat(v.Load((32u + (8u * uint(0))))) < 100.0f); tint_symbol_12(v, 32u, tint_symbol_8(v, 32u))) {
    }
  }
  {
    [loop] for(tint_symbol_13(v, 16u, 2.0f); (asfloat(v.Load(16u)) < 100.0f); tint_symbol_13(v, 16u, 3.0f)) {
    }
  }
}
