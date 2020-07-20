# SPIR-V Reader

This component translates SPIR-V written for Vulkan into the Tint AST.

The SPIR-V reader entry point is `tint::reader::spirv::Parser`, which
implemented the Reader interface in `tint::reader::Reader`.

It's usable from the Tint command line sample:

    # Dump the Tint AST after reading SPIR-V.
    tint --dump-ast wgsl a.spv

    # Translate SPIR-V into WGSL.
    tint --format wgsl a.spv

## Validation

The SPIR-V module must pass validation for the `SPV_ENV_WEBGPU_0` target
environment in SPIRV-Tools.

That set of rules is _experimental_ and was originally intended
to constraint SPIR-V modules being ingested directly by the WebGPU API.
Those rules are now too restrictive, because some amount of sanitization
and normalization occurs during translation from SPIR-V to WGSL.
The validation rules will be relaxed at some point TBD.

Generally, validation of _functionality_ used will remain, e.g. WebGPU currently
does not support `CullDistance` or subgroup operations.

However, detailed rules about the form of SPIR-V can be relaxed, e.g. the
requirement to use SPIR-V 1.3, and restrictive rules about statically unreachable
code.

## Feedback

Please file issues at https://crbug.com/tint, and put `spirv-reader` in the issue title.

## TODO

_Terse, unsorted, and in addition to TODOs scattered in the code_

Images. Still under discussion at W3C

NonWritable (decoration 24), on storage buffer or image

NonReadable (decoration 25), on storage buffer or image

Matrix layout:

- MatrixStride (decoration 7)
- RowMajor (decoration 4), ColMajor (decoration 5)

Atomics

Spec constants without specialization, only for the expressions (for vector mixed size construction)

?? Can't have unconditional break at end of continue construct
  - OpBranch to exit
  - OpBranchConditional both arms exit

Hoisting (for dominance) for non-storable values:
  hoist pointers from:
    - opcopy object
    - access chain (and its base)
    - ImageTexelPointer (and its base)

Select (opcode 169) over arrays and structures, allowed in SPIR-V 1.4

Decorations: others?

Bitfield operations

Extended width math

Dot product, outer product

SRem, FRem - might be weakened in Vulkan?

Builtins:

- any
- all
- isNan
- isInf
- bit count
- bit reverse

CFG corner cases
- loop header with distinct truebranch falsebranch
