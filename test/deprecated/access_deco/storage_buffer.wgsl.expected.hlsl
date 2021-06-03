
RWByteAddressBuffer sb : register(u0, space0);

[numthreads(1, 1, 1)]
void main() {
  float x = asfloat(sb.Load(0u));
  return;
}

