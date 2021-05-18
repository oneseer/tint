struct S {
  int i;
};
struct Globals {
  S V;
};

[numthreads(1, 1, 1)]
void main() {
  Globals globals = {{0}};
  const int i = globals.V.i;
  return;
}

