SKIP: FAILED

#version 310 es
precision mediump float;

struct Constants {
  uint zero;
};

uniform Constants constants;

struct Result {
  uint value;
};

Result result;

struct TestData {
  int data[3];
};

TestData s;

int runTest() {
  int atomic_result = 0;
  InterlockedOr(s.data[(0u + uint(constants.zero))], 0, atomic_result);
  return atomic_result;
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol() {
  result.value = uint(runTest());
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: 0:24: 'InterlockedOr' : no matching overloaded function found 
ERROR: 0:24: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



