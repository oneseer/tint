builtins/ignore/storage_buffer.wgsl:9:5 warning: use of deprecated builtin
    ignore(s);
    ^^^^^^

builtins/ignore/storage_buffer.wgsl:10:5 warning: use of deprecated builtin
    ignore(s.i);
    ^^^^^^

RWByteAddressBuffer s : register(u0, space0);

[numthreads(1, 1, 1)]
void main() {
  s;
  s;
  return;
}
