Texture2D t_f : register(t0, space0);

[numthreads(1, 1, 1)]
void main() {
  const Texture2D f = t_f;
  return;
}

