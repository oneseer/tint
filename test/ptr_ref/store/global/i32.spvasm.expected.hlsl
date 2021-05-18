struct Globals {
  int I;
};

[numthreads(1, 1, 1)]
void main() {
  Globals globals = {0};
  globals.I = 0;
  globals.I = 123;
  globals.I = ((100 + 20) + 3);
  return;
}

