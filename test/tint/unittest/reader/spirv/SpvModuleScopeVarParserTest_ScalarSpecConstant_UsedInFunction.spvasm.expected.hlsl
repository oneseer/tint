#ifndef WGSL_SPEC_CONSTANT_0
#define WGSL_SPEC_CONSTANT_0 2.5f
#endif
static const float myconst = WGSL_SPEC_CONSTANT_0;

float x_100() {
  return (myconst + myconst);
}

void main_1() {
  return;
}

void main() {
  main_1();
  return;
}
