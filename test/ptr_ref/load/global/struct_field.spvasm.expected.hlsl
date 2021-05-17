struct S {
  int i;
};

S V;

[numthreads(1, 1, 1)]
void main() {
  int i;
  const int x_15 = V.i;
  i = x_15;
  return;
}

