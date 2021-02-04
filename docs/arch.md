# Tint Architecture

```
                   ┏━━━━━━━━┓                   ┏━━━━━━┓
                   ┃ SPIR━V ┃                   ┃ WGSL ┃
                   ┗━━━━┃━━━┛                   ┗━━━┃━━┛
                        ▼                           ▼
              ┏━━━━━━━━━┃━━━━━━━━━━━━━━━━━━━━━━━━━━━┃━━━━━━━━┓
              ┃         ┃          Reader           ┃        ┃
              ┃         ┃                           ┃        ┃
              ┃ ┏━━━━━━━┻━━━━━━┓             ┏━━━━━━┻━━━━━━┓ ┃
              ┃ ┃ SPIRV━Reader ┃             ┃ WGSL━Reader ┃ ┃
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
  ┃ Clone ┃         ┆        ┃ Type Determiner ┃       ┆
  ┗━━━┳━━━┛         ┆        ┗━━━━━━━━━━━━━━━━━┛       ┆
      ▲             └┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┃┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┘
      ┃                               ▼
      ┃       ┏━━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━┓
      ┃       ┃                    Program                   ┃
      ┃       ┃                  (immutable)                 ┃
      ┗━━━━━━◄┫  ┏━━━━━┓ ┏━━━━━━━┓ ┏━━━━━━━━━━┓ ┏━━━━━━━━━┓  ┃
              ┃  ┃ AST ┃ ┃ Types ┃ ┃ Semantic ┃ ┃ Symbols ┃  ┃
              ┃  ┗━━━━━┛ ┗━━━━━━━┛ ┗━━━━━━━━━━┛ ┗━━━━━━━━━┛  ┃
              ┗━━━━━━━━━━━━━━━━━┳━━━━━━━━━━┳━━━━━━━━━━━━━━━━━┛
                                ▼          ▼
                                ┃    ┏━━━━━┻━━━━━┓
                                ┃    ┃ Transform ┃
                                ┃    ┗━━━━━┳━━━━━┛
            ┏━━━━━━━━━━━┓       ▼          ▼       ┏━━━━━━━━━━━┓
            ┃ Validator ┃◄━━━━━━┻━━━━━┳━━━━┻━━━━━━►┃ Inspector ┃
            ┗━━━━━━━━━━━┛             ┃            ┗━━━━━━━━━━━┛
                                      ┃
                                      ▼
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃                                  Writer                                  ┃
┃                                                                          ┃
┃ ┏━━━━━━━━━━━━━━┓    ┏━━━━━━━━━━━━━┓    ┏━━━━━━━━━━━━━┓    ┏━━━━━━━━━━━━┓ ┃
┃ ┃ SPIRV-Writer ┃    ┃ WGSL-Writer ┃    ┃ HLSL-Writer ┃    ┃ MSL-Writer ┃ ┃
┃ ┗━━━━━━━┳━━━━━━┛    ┗━━━━━━┳━━━━━━┛    ┗━━━━━━┳━━━━━━┛    ┗━━━━━━┳━━━━━┛ ┃
┗━━━━━━━━━┃━━━━━━━━━━━━━━━━━━┃━━━━━━━━━━━━━━━━━━┃━━━━━━━━━━━━━━━━━━┃━━━━━━━┛
          ▼                  ▼                  ▼                  ▼
     ┏━━━━┻━━━┓          ┏━━━┻━━┓           ┏━━━┻━━┓            ┏━━┻━━┓
     ┃ SPIR━V ┃          ┃ WGSL ┃           ┃ HLSL ┃            ┃ MSL ┃
     ┗━━━━━━━━┛          ┗━━━━━━┛           ┗━━━━━━┛            ┗━━━━━┛
```

## Reader

Readers are responsible for parsing a shader program and populating a
`ProgramBuilder` with the parsed AST, type and symbol information.

The WGSL reader is a recursive descent parser. It closely follows the WGSL
grammar in the naming of the parse methods.

## ProgramBuilder

A `ProgramBuilder` has a number of methods that can be used to construct a
program.

Once the program is fully assembled, a `Program` is built from the
`ProgramBuilder` by `std::move()`ing the `ProgramBuilder` to a new `Program`
object.  This build process internally uses the `TypeDeterminer` to generate the
`Program`'s semantic information.

At any time before building the `Program`, `ProgramBuilder::IsValid()` may be
called to ensure the AST is **structurally** correct. This checks that things
like `if` statements have a condition and body attached.

A later phase of processing, Validation, will check properties of the
semantically resolved `Program` such as whether array strides satisfy all the
requirements in the WGSL specification.

Once the `Program` is built, the `ProgramBuilder` must not be used again, and
resulting the `Program` is fully immutable. If further changes to the `Program`
are needed (say via a `Transform`) then a new `Program` needs to be built by
first cloning the `Program` into a new `ProgramBuilder`.

Unlike `Program`s, `ProgramBuilder`s are not part of the public Tint API.

## AST

The Abstract Syntax Tree is a directed acyclic graph of `ast::Node`s which
encode the syntactic structure of the WGSL program.

The root of the AST is the `ast::Module` class which holds each of the declared
functions, variables and user defined types (type aliases and structures).

Each `ast::Node` represents a **single** part of the program's source, and so
`ast::Node`s are not shared, and there must be no diamond dependencies in the
AST.

The AST does not perform any verification of its content. For example, the
`ast::StrideDecoration` node has numeric stride parameter, which is a count of
the number of bytes from the start of one array element to the start of the
next. The AST node itself does not constrain the set of stride values that you
can set, aside from storing it as an unsigned integer.

## Types

Types are constructed during the Reader and Type Determination phases, and are
held by the `Program` or `ProgramBuilder`. AST and semantic nodes can both
reference types.

Each `type::Type` node **uniquely** represents a fundamental WGSL type within
the program, so you can compare `type::Type*` pointers to check for WGSL type
equality.

## Semantic information

Semantic information is held by `semantic::Node`s which describe the program in
a higher / more abstract level to the AST. This includes information such as
the resolved type of each expression, the resolved overload of an intrinsic
function call, and the variables used by a each function.

Semantic information is generated during the `Program` build phase, via the
`TypeDeterminer`.

The `semantic::Info` class holds a map of `ast::Node`s to `semantic::Node`s.
This map is **many-to-one** - i.e. while a AST node might have a single
corresponding semantic node, the reverse may not be true. For example:
many `ast::IdentifierExpression` nodes may map to a single `semantic::Variable`,
and so the `semantic::Variable` does not have a single corresponding
`ast::Node`.

Unlike `ast::Node`s, semantic nodes may not necessarily form a directed acyclic
graph, and the semantic graph may contain diamonds.

## Symbols

Symbols represent a unique string identifier in the source program. These string
identifiers are transformed into symbols within the `Reader`.

During the Writer phase, symbols are emitted again as strings using a `Namer`.
A `Namer` may output the symbol in any form that preserves the uniqueness of
that symbol.

## Type Determiner

When the `Program` is built from the `ProgramBuilder`, the `TypeDeterminer` is
automatically used to analyze the AST and type information and to generate the
`Program`'s semantic information.

The `TypeDeterminer` will do the minimal amount of validation required in order
to always be accessing valid nodes, reporting any errors found in the
`Program`'s diagnostics. Even if the `TypeDeterminer` doesn't generate any
errors doesn't mean the generated `Program` is semantically valid. Use the
`Validator` to check for a `Program`'s final, semantic correctness.

## Program

A `Program` holds the same information as a `ProgramBuilder` along with semantic
information generated by the `TypeDeterminer`.

Like `ProgramBuilder`, `Program::IsValid()` may be called to ensure the AST is
structurally correct and that the `TypeDeterminer` did not report any errors.
`Program::IsValid()` does not perform semantic validation, use the `Validator`
to check for a `Program`'s final, semantic correctness.

Unlike the `ProgramBuilder`, a `Program` is fully immutable, and is part of the
public Tint API. The immutable nature of `Program`s make these entirely safe
to share between multiple threads without the use of synchronization primitives.

## Validation

The `Validator` checks a `Program` for semantic correctness, and reports any
validation errors found. Attempting to pass a `Program` that does not pass
validation on to later stages will result in undefined behavior.

## Inspector

The inspectors job is to go through the `Program` and pull out various pieces of
information. The information may be used to pass information into the downstream
compilers (things like specialization constants) or may be used to pass into
transforms to update the AST before generating the resulting code.

The input `Program` to the inspector must be valid (pass validation).

## Transforms

There maybe various transforms we want to run over the `Program`.
This is for things like Vertex Pulling or Robust Buffer Access.

A transform operates by cloning the input `Program` into a new `ProgramBuilder`,
applying the required changes, and then finally building and returning a new
output `Program`.

The input `Program` to a transform must be valid (pass validation).
If the input `Program` of a transform is valid then the output of the transform
is also guaranteed to be valid.

## Writers

A writer is responsible for writing the `Program` in the target shader language.

The input `Program` to a writer must be valid (pass validation).
