struct S {
  int i;
};
struct Globals {
  S V;
};

[numthreads(1, 1, 1)]
void main() {
  Globals globals = {{0}};
  globals.V.i = 5;
  return;
}

