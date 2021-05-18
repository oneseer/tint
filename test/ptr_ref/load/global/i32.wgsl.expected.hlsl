struct Globals {
  int I;
};

[numthreads(1, 1, 1)]
void main() {
  Globals globals = {0};
  const int i = globals.I;
  const int use = (i + 1);
  return;
}

