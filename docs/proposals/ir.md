# Proposal: Tint Intermediate Representation

- **Authors**: bclayton
- **Original Proposal**: jrprice
- **Status**: Draft

## High level goal

To introduce a new Intermediate Representation which the Tint transforms and
writers can use. This should:

- Simplify writing and maintaining transforms
- Improve tint performance
- Lower barrier-to-entry for new developers

## Background

Tint is a relatively young project, but has evolved considerably since the first working prototype.

Tint's original design held only a single representation - the AST:

- Readers (WGSL / SPIR-V) would construct a Program holding a mutable AST
- The AST internally held semantic information (expression types, etc)
- The AST was validated after reading by the `Validator`
- Transforms would mutate the AST in-place
- Writers (WGSL, HLSL, MSL, SPIR-V) would traverse the AST and emit the output language

Since then, there have been a few significant changes to the design:

- Programs have become fully immutable. \
  Transforms clone the whole program, making modifications as part of the
  cloning process. This fixed a large number of bugs where code was accidentally
  mutating state, affecting other systems.
  This also prevents a whole class of thread-safety issues where the client
  application could modify a `Program` while it is in use by another thread.
- The AST no longer internally holds semantic information, but is instead held
  externally to the AST, which can be obtained up via a map lookup on the AST
  node. The old `Validator` class was reworked into the new `Resolver`, which
  performs the old validation along now emitting this semantic information as
  `tint::sem` nodes. This semantic information can be used by the transforms
  and the writers, greatly reducing the amount of duplicated, complex logic
  across the codebase.
- As transforms modify the structure of the program, and transforms now depend
  on semantic information, a full 'resolve' process needs to be run between each
  transform. While this has the benefits of ensuring that each transform's
  output is fully validated, it comes at a relatively heavily performance cost.

At the time of writing the current architecture can be visualized as:

```text
                   ┏━━━━━━━━┓                   ┏━━━━━━┓
                   ┃ SPIR━V ┃                   ┃ WGSL ┃
                   ┗━━━━┃━━━┛                   ┗━━━┃━━┛
                        ▼                           ▼
              ┏━━━━━━━━━┃━━━━━━━━━━━━━━━━━━━━━━━━━━━┃━━━━━━━━┓
              ┃         ┃          Reader           ┃        ┃
              ┃         ┃                           ┃        ┃
              ┃ ┏━━━━━━━┻━━━━━━┓             ┏━━━━━━┻━━━━━━┓ ┃
              ┃ ┃ SPIRV-Reader ┃             ┃ WGSL-Reader ┃ ┃
              ┃ ┗━━━━━━━━━━━━━━┛             ┗━━━━━━━━━━━━━┛ ┃
              ┗━━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━━━━━━┛
                                      ▼
                    ┏━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━┓
                    ┃           ProgramBuilder          ┃
                    ┃             (mutable)             ┃
      ┏━━━━━━━━━━━━►┫   ┏━━━━━┓ ┏━━━━━━━┓ ┏━━━━━━━━━┓   ┃
      ┃             ┃   ┃ AST ┃ ┃ Types ┃ ┃ Symbols ┃   ┃
      ┃             ┃   ┗━━━━━┛ ┗━━━━━━━┛ ┗━━━━━━━━━┛   ┃
      ┃             ┗━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━┛
      ┃                               ▼
      ┃             ┌┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┃┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┐
      ▲             ┆ Build           ▼                ┆
  ┏━━━┻━━━┓         ┆        ┏━━━━━━━━┻━━━━━━━━┓       ┆
  ┃ Clone ┃         ┆        ┃    Resolver     ┃       ┆
  ┗━━━┳━━━┛         ┆        ┗━━━━━━━━━━━━━━━━━┛       ┆
      ▲             └┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┃┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┘
      ┃                               ▼
      ┃       ┏━━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━┓
      ┃       ┃                    Program                   ┃
      ┃       ┃                  (immutable)                 ┃
      ┣━━━━━━◄┫  ┏━━━━━┓ ┏━━━━━━━┓ ┏━━━━━━━━━━┓ ┏━━━━━━━━━┓  ┃
      ┃       ┃  ┃ AST ┃ ┃ Types ┃ ┃ Semantic ┃ ┃ Symbols ┃  ┃
      ┃       ┃  ┗━━━━━┛ ┗━━━━━━━┛ ┗━━━━━━━━━━┛ ┗━━━━━━━━━┛  ┃
      ┃       ┗━━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━━━━━━━━━┛
      ▲                               ▼
┏━━━━━┻━━━━━┓                         ┃             ┏━━━━━━━━━━━┓
┃ Transform ┃◄━━━━━━━━━━━━━━━━━━━━━━━━╋━━━━━━━━━━━━►┃ Inspector ┃
┗━━━━━━━━━━━┛                         ┃             ┗━━━━━━━━━━━┛
                                      ▼
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃                                  Writers                                    ┃
┃                                                                             ┃
┃ ┏━━━━━━━━━━━━━━┓┏━━━━━━━━━━━━━┓┏━━━━━━━━━━━━━┓┏━━━━━━━━━━━━━┓┏━━━━━━━━━━━━┓ ┃
┃ ┃ SPIRV-Writer ┃┃ WGSL-Writer ┃┃ HLSL-Writer ┃┃ GLSL-Writer ┃┃ MSL-Writer ┃ ┃
┃ ┗━━━━━━━┳━━━━━━┛┗━━━━━━┳━━━━━━┛┗━━━━━━┳━━━━━━┛┗━━━━━━┳━━━━━━┛┗━━━━━━┳━━━━━┛ ┃
┗━━━━━━━━━┃━━━━━━━━━━━━━━┃━━━━━━━━━━━━━━┃━━━━━━━━━━━━━━┃━━━━━━━━━━━━━━┃━━━━━━━┛
          ▼              ▼              ▼              ▼              ▼
     ┏━━━━┻━━━┓      ┏━━━┻━━┓       ┏━━━┻━━┓       ┏━━━┻━━┓        ┏━━┻━━┓
     ┃ SPIR-V ┃      ┃ WGSL ┃       ┃ HLSL ┃       ┃ GLSL ┃        ┃ MSL ┃
     ┗━━━━━━━━┛      ┗━━━━━━┛       ┗━━━━━━┛       ┗━━━━━━┛        ┗━━━━━┛
```

## Motivations

There are two major motivations for wanting to introduce an intermediate
representation:

### 1. Transforms currently modify the AST, which is a difficult form to operate on

Consider a transform that wants to transform a `&&` binary expression into
statements that explicitly perform short-circuiting. For example:

```rust
let x = a() && b();
```

Will transform into:

```rust
var tmp = a();
if a {
    tmp = b();
}
let x = tmp;
```

This is a relatively tricky transform to implement even for the simple case,
but now consider:

```rust
for (var i = 0; a(i) && b(); i++) {
    // body
}
```

With this for-loop, we need to ensure that `b()` is only called if `a(i)`
returns true. One solution is to transform the `for` loop to a `loop`:

```rust
var i = 0;
loop {
    var tmp = a(i);
    if a {
        tmp = b();
    }
    if (!tmp) {
        break;
    }

    // body
}
```

This is a complex and error prone transformation to perform, and worse still,
there are multiple transforms that may need to perform statement injection, and
will have to deal with this `for` loop problem.

By introducing an intermediate representation for transforms to operate on, many
of these problems simply do not exist. For the example above, there would be a
single loop form which supports multiple statements for a loop conditional.

Using an IR would also address difficulties such as:

- Dealing with shadowing (ensuring that the insertion of a new variable
  declaration does not affect the symbol resolution).
- Handling statement insertion above `else if (expr)` statements.
- Decomposing statements and expressions for ensuring strict execution order.

### 2. Cloning and re-resolving after each transform is expensive

As each input Program to a transform is immutable, the transform needs to
produce a new transformed AST, which needs to be re-resolved before being
passed to the next transform or writer. \
In early development, there were only a handful of transforms and there were
few lengthy transform chains, so this overhead could be justified. However,
due to evolution of the WGSL language and the discovery of backend compiler
issues we need to work around, we've had to vastly increase the number of
transformations we need to perform. At the time of writing the HLSL writer
requires 17 separate AST transformations - and this is excluding the optional
transformations for robustness and remapping.

## Intermediate Representation Design

TODO: Describe the structure of this IR form.

- SSA
- Simplified structure control flow

## Roadmap

Outlined below is a series of tasks that would let us migrate Tint to using an
intermediate representation, without needing to make large breaking changes to
the existing code.

### 1. Add a new IR namespace and types

Similarly to `src/tint/ast` and `src/tint/sem`, we add `src/tint/ir`, which will
hold the `tint::ir` namespace and its data types.

### 2. Add a new `IRBuilder`

The `IRBuilder` will take the Program's AST and semantic information, and build
the IR:

```text
   ┏━━━━━━━━━━━━━━━┓
   ┃      AST      ┃
   ┃ tint::ast::*  ┃
   ┗━━━━━━━┃━━━━━━━┛
           ▼
       Resolver
           ▼
   ┏━━━━━━━┃━━━━━━━┓
   ┃   Semantic    ┃
   ┃ tint::sem::*  ┃
   ┗━━━━━━━┃━━━━━━━┛
           ▼
       IRBuilder
           ▼
   ┏━━━━━━━┃━━━━━━━┓
   ┃       IR      ┃
   ┃  tint::ir::*  ┃
   ┗━━━━━━━━━━━━━━━┛
```

### 3. Add a new `ASTBuilder`

The `ASTBuilder` builds a new AST from the IR. \
The `Resolver` is used to validate this AST and rebuild the semantic
information for downstream stages that need this information:

```text
   ┏━━━━━━━━━━━━━━━┓
   ┃       IR      ┃
   ┃  tint::ir::*  ┃
   ┗━━━━━━━┃━━━━━━━┛
           ▼
      ASTBuilder
           ▼
   ┏━━━━━━━┃━━━━━━━┓
   ┃      AST      ┃
   ┃ tint::ast::*  ┃
   ┗━━━━━━━┃━━━━━━━┛
           ▼
       Resolver
           ▼
   ┏━━━━━━━┃━━━━━━━┓
   ┃   Semantic    ┃
   ┃ tint::sem::*  ┃
   ┗━━━━━━━━━━━━━━━┛
```

The initial implementation of the `ASTBuilder` may produce very hard to read
code (similar to the SPIR-V reader output). We may wish to improve the
human-readability of its output by:

- Preserving original variable names where possible.
- Folding single use `let` declarations where possible.
- Determine what type of loop should be emitted (`loop`, `for`, `while`) based
  on the loop body, initializer, conditional and continuing blocks.
  The originally declared loop style may also want to be taken into consideration.
- Determine how to structure `else if` chains so they are not deeply nested.

### 4. Add `tint::transform::AST` and `tint::transform::IR` interfaces

`tint::transform::AST` and `tint::transform::IR` would both derive from the
existing `tint::transform::Transform` interface.

All existing transforms would derive from `tint::transform::AST` instead of
`tint::transform::Transform` as they do now.

The new `tint::transform::IR` interface will be used for transforms that mutate
programs in the intermediate representation.

To aid in migration to this proposal, Tint will initially support both
`tint::transform::AST` and `tint::transform::IR` transforms.

Calling the public interface `tint::transform::Transform::Run()` on a
`tint::transform::IR` transform would involve:

- Building the IR by invoking the `IRBuilder`
- Performing the transformation in IR
- Invoking the `ASTBuilder` to re-build the AST
- Invoking the `Resolver` to produce a new validated `Program` with semantic
  information.

This is clearly even more expensive than the current resolve-after-each
transform process, but once we start executing `IRTransform`
sequentially, we can reduce the hops between IR <-> AST/SEM to the boundaries of
`ASTTransform`s and `IRTransform`s.

As the IR is an internal data type, not exposed via the public Tint interface,
sequential `IRTransform`s can mutate the same IR structures without the need to
make cloned copies.

For example, with these the chain of transforms, we start to see the benefits
between Transforms C → D → E:

``` text
   ┏━━━━━━━━━━━━━━┓
   ┃ Transform A  ┃
   ┃ ASTTransform ┃
   ┗━━━━━━┃━━━━━━━┛
          ▼ AST
       Resolver
          ▼ AST + SEM
   ┏━━━━━━┃━━━━━━━┓
   ┃ Transform B  ┃
   ┃ ASTTransform ┃
   ┗━━━━━━┃━━━━━━━┛
          ▼ AST
      Resolver
          ▼ AST + SEM
      IRBuilder
          ▼ IR
   ┏━━━━━━┃━━━━━━━┓
   ┃ Transform C  ┃
   ┃ IRTransform  ┃
   ┗━━━━━━┃━━━━━━━┛
          ▼ IR
   ┏━━━━━━┃━━━━━━━┓
   ┃ Transform D  ┃
   ┃ IRTransform  ┃
   ┗━━━━━━┃━━━━━━━┛
          ▼ IR
   ┏━━━━━━┃━━━━━━━┓
   ┃ Transform E  ┃
   ┃ IRTransform  ┃
   ┗━━━━━━┃━━━━━━━┛
          ▼ IR
       ASTBuilder
          ▼ AST
      Resolver
          ▼ AST + SEM
   ┏━━━━━━┃━━━━━━━┓
   ┃ Transform F  ┃
   ┃ ASTTransform ┃
   ┗━━━━━━┃━━━━━━━┛
          ▼ AST
      Resolver
          ▼ AST + SEM
```

To accomplish this, the `tint::transform::Manager` will need to detect the
transform boundaries of `IRTransform`s and `ASTTransform`s, and pass the `IR`
directly between runs of the `IRTransform`s.

As the number of transforms migrate from `ASTTransform` to `IRTransform`,
performance should dramatically increase, and transform complexity should
dramatically reduce.

### 5. Migrate writers to consume `IR` instead of AST + SEM

Some writers could be simplified by using the IR representation instead of
consuming the AST + SEM information. The most likely writer to benefit from this
would be the SPIR-V writer, as SPIR-V is far closer to the IR representation
than the AST.

In the future Tint may wish to directly emit DXIL or DXBC. Similarly to the
SPIR-V writer, it would likely be simpler to use the IR representation instead
of the AST + SEM.
