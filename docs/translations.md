# Translations

This document attempts to document how WGSL translates into the various backends
for the cases where the translation is not a direct mapping.

# Access Control

## HLSL
 * ReadOnly -> `ByteAddressBuffer`
 * ReadWrite -> `RWByteAddressBuffer`

## MSL
 * ReadOnly -> `const`


# Builtin Decorations
Name | MSL | HLSL
=====|=====|======
position | position | SV_Position
vertex_idx | vertex_id | SV_VertexID
instance_idx | instance_id| SV_InstanceID
front_facing | front_facing | SV_IsFrontFacing
frag_coord | position | SV_Position
frag_depth | depth(any) | SV_Depth
local_invocation_id | thread_position_in_threadgroup | SV_GroupThreadID
local_invocation_idx | thread_index_in_threadgroup | SV_GroupIndex
global_invocation_id | thread_position_in_grid | SV_DispatchThreadID


# Builtins Methods
Name | MSL | HLSL
=====|=====|======
abs | fabs or abs | abs
acos | acos | acos
all | all | all
any | any | any
asin | asin | asin
atan | atan | atan
atan2 | atan2 | atan2
ceil | ceil | ceil
clamp | clamp | clamp
cos | cos | cos
cosh | cosh | cosh
countOneBits | popcount | countbits
cross | cross | cross
determinant | determinant | determinant
distance | distance | distance
dot | dot | dot
dpdx | dpdx | ddx
dpdxCoarse | dpdx | ddx_coarse
dpdxFine | dpdx | ddx_fine
dpdy | dpdy | ddy
dpdyCoarse | dpdy | ddy_coarse
dpdyFine | dpdy | ddy_fine
exp | exp |  exp
exp2 | exp2 | exp2
faceForward | faceforward | faceforward
floor | floor | floor
fma | fma | fma
fract | fract | frac
fwidth | fwidth | fwidth
fwidthCoarse | fwidth | fwidth
fwidthFine | fwidth | fwidth
inverseSqrt | rsqrt | rsqrt
isFinite | isfinite | isfinite
isInf | isinf | isinf
isNan | isnan | isnan
isNormal | isnormal |
length | length | length
log | log | log
log2 | log2 | log2
max | fmax or max | max
min | fmin or min | min
mix | mix | mix
normalize | normalize | normalize
outerProduct | |
pow | pow | pow
reflect | reflect | reflect
reverseBits | reverse_bits | reversebits
round | round | round
select | select |
sign | sign | sign
sin | sin | sin
sinh | sinh | sinh
smoothStep | smoothstep | smoothstep
sqrt | sqrt | sqrt
step | step | step
tan | tan | tan
tanh | tanh | tanh
trunc | trunc | trunc

# Short-circuting
## HLSL
TODO(dsinclair): Nested if's

## SPIR-V
TODO(dsinclair): Nested if's

# Storage classes
TODO(dsinclair): do ...

# Storage buffers
## HLSL
TODO(dsinclair): Rewriting of accessors to loads

# Loop blocks
## HLSL
TODO(dsinclair): Rewrite with bools

## MSL
TODO(dsinclair): Rewrite with bools

# Input / Output storage class
## HLSL
TODO(dsinclair): Structs and params

## MSL
TODO(dsinclair): Structs and params

# Discard
## HLSL
 * `discard`

## MSL
 * `discard_fragment()`


# Specialization constants
## HLSL
```
#ifndef WGSL_SPEC_CONSTANT_<id>
-- if default provided
#define WGSL_SPEC_CONSTANT_<id> default value
-- else
#error spec constant required for constant id
--
#endif
static const <type> <name> = WGSL_SPEC_CONSTANT_<id>
```

## MSL
`[[function_constant(<id>)]]`
