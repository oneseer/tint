struct S {
  int i;
};

[numthreads(1, 1, 1)]
void main() {
  S V;
  int i = V.i;
  return;
}

