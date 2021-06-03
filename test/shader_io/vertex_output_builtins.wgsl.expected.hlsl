SKIP: FAILED



Validation Failure:
struct tint_symbol {
  float4 value : SV_Position;
};

tint_symbol main() {
  const tint_symbol tint_symbol_1 = {float4(1.0f, 2.0f, 3.0f, 4.0f)};
  return tint_symbol_1;
}


warning: DXIL.dll not found.  Resulting DXIL will not be signed for use in release environments.

error: validation errors
Function: main: error: Not all elements of output SV_Position were written. Use /Zi for source location.
Function: main: error: Not all elements of SV_Position were written. Use /Zi for source location.
Validation failed.


