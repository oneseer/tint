[numthreads(1, 1, 1)]
void main() {
  int exponent = 0;
  const float significand = frexp(1.230000019f, exponent);
  return;
}

