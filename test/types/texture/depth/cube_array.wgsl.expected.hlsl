TextureCubeArray t_f : register(t0, space0);

[numthreads(1, 1, 1)]
void main() {
  const TextureCubeArray f = t_f;
  return;
}

