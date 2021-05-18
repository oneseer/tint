struct S {
  int i;
};
struct Globals {
  S V;
};

[numthreads(1, 1, 1)]
void main() {
  Globals globals = {{0}};
  int i = 0;
  const int x_15 = globals.V.i;
  i = x_15;
  return;
}

