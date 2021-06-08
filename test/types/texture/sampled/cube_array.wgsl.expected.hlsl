TextureCubeArray<float4> t_f : register(t0, space0);
TextureCubeArray<int4> t_i : register(t1, space0);
TextureCubeArray<uint4> t_u : register(t2, space0);

[numthreads(1, 1, 1)]
void main() {
  const TextureCubeArray<float4> f = t_f;
  const TextureCubeArray<int4> i = t_i;
  const TextureCubeArray<uint4> u = t_u;
  return;
}

