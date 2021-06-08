Texture2D<float4> t : register(t0, space0);

[numthreads(1, 1, 1)]
void main() {
  int2 tint_tmp;
  t.GetDimensions(tint_tmp.x, tint_tmp.y);
  const int2 dims = tint_tmp;
  return;
}

