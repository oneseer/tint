struct Globals {
  int I;
};

[numthreads(1, 1, 1)]
void main() {
  Globals globals = {0};
  globals.I = 0;
  const int x_9 = globals.I;
  const int x_11 = (x_9 + 1);
  return;
}

