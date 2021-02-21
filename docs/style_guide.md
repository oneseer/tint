# Tint style guide

* Generally, follow the [Chromium style guide for C++](https://chromium.googlesource.com/chromium/src/+/HEAD/styleguide/c++/c++.md)
  which itself is built on the [Google C++ style guide](https://google.github.io/styleguide/cppguide.html).

* Overall try to use the same style and convention as code around your change.

* Code must be formatted. Use `clang-format` with the provided [.clang-format](../.clang-format)
  file.  The `tools/format` script runs the formatter.

* Code should not have linting errors. The `tools/lint` script runs the linter.

* Do not use C++ exceptions for C++ RTTI.

* Generally, avoid `assert`.  Instead, issue a diagnostic and fail
  gracefully, possibly by returning an error sentinel value.

* Use `type` as part of a name only when the name refers to a type
  in WGSL or another shader language processed by Tint.  If the concept you are
  trying to name is about distinguishing between alternatives, use `kind` instead.

## Compiler support

Tint requires C++11.

Downstream projects that integrate Tint might not upgrade to newer
compilers as quickly as Chromium or Google.  Therefore we strive
to follow Abseil's 5-year rule (see [What we
promise](https://abseil.io/about/compatibility#what-we-promise)):

> We will support language versions, compilers, platforms, and workarounds as needed
> for 5 years after their replacement is available, when possible.

TODO(dneto): What compiler/platforms aret tested? Should work?

## Test code

We might relax the above rules rules for test code, since test code
shouldn't ship to users.

However, test code should still be readable and maintainable.

For test code, the tradeoff between redability and maintainability
and other factors is weighted even more strongly toward readability
and maintainability.



