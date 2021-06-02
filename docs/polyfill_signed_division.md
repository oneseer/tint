# Polyfilling signed integer division

This is prompted by https://github.com/gpuweb/gpuweb/issues/1774.

Integer division and modulus should behave so that:

   quotient = a/b if an integer, or an integer nearest a/b, such that:
   a * b = quotient * b + (a % b)

This identity makes the Euclidean algorithm work.

When a/b is not an integer, and either a or b is negative, it's
not clear if the integer (a/b) result should be rounded down or up.

Underlying shader languages have inconsistent rounding behaviour:

* C11, C++11: implementation-defined
* C++14 and later: truncation
* MSL: truncation (inherits from C++14)
* SPIR-V: implementation-defined, and see more below.
* HLSL: unclear

For modulus and remainder:

* Vulkan SPIR-V: OpSRem and OpSMod: if either operand is negative, the result is undefined.
   May as well use OpUDiv
* HLSL: % is only defined if both sides are positive, or both sides are negative.


## Unsigned division

For integers x, y, with 0 <= x and 0 < y, there are unique integers
q (the quotient) and r (the remainder) such that:

    x = q * y + r, where
    0 <= r < y

The quotient is taken to be "the" integer division of x by y.

## Signed division

If either x or y is negative, and b is non-zero, there are two natural choices
for q:

    q_rtz is real-valued x/y but rounded toward zero (truncation)
    q_rtn is real-valued x/y but rounded negative infinity.

The trend in C-family languages is to use truncation, i.e. `q_rtz`.

Computing `q_rtz` in in terms of unsigned integer division is done as follows:

    q_rtz = abs(x) / abs(y) * sign(x) * sign(y)      [algorithm 1]

where sign(w) is 1 when x < 0 and -1 when w > 0.

Then define the signed remainder from:

    x = q_rtz * y + r

that is:

    r = x - q_rtz * y

### Algorithm 1 in pseudo-code

    // Ignoring y = 0 case.
    fn sdiv(x: i32, y: i32) -> i32 {
      let q_abs = u32(x) / u32(y);
      return select(i32(q_abs), -i32(q_abs), (x<0) != (y<0));
    }

## Table of examples

x | y | float x/y | abs(x) | abs(y) | int(abs(x)/abs(y)) | sign(x) | sign(y) | sign(x) * sign(y) | int(abs(x)/abs(y)) * sign(x) * sign(y) | &nbsp;
-- | -- | -- | -- | -- | -- | -- | -- | -- | -- | --
15 | 4 | 3.75 | 15 | 4 | 3 | 1 | 1 | 1 | 3 | &nbsp;
15 | -4 | -3.75 | 15 | 4 | 3 | 1 | -1 | -1 | -3 | &nbsp;
-15 | 4 | -3.75 | 15 | 4 | 3 | -1 | 1 | -1 | -3 | &nbsp;
-15 | -4 | 3.75 | 15 | 4 | 3 | -1 | -1 | 1 | 3 | &nbsp;
