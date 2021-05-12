struct S {
  int i;
};

[numthreads(1, 1, 1)]
void main() {
  S V;
  V.i = 5;
  return;
}

