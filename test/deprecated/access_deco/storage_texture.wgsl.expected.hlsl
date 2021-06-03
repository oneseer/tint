RWTexture2D<float4> tex : register(u0, space0);

[numthreads(1, 1, 1)]
void main() {
  int2 tint_tmp;
  tex.GetDimensions(tint_tmp.x, tint_tmp.y);
  int2 x = tint_tmp;
  return;
}

