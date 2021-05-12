struct S {
  int i;
};

[numthreads(1, 1, 1)]
void main() {
  int i;
  S V;
  const int x_14 = V.i;
  i = x_14;
  return;
}

