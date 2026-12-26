# Portable source measurement

`tools/hstport.py` measures whether each reconstructed source in `src/eboot/` and `src/sharing_main/` is accepted by
Clang for Windows x64, Windows x86, Android arm64, Android armv7, and Android x64. It does not change the game
sources. Each translation unit is compiled with `-c` to a temporary object outside the repository; the check does not
link an executable or run it. Unresolved platform functions are therefore outside this measurement.

The source language comes from the HSTMATCH `lang=` field. Legacy headers without that field follow the existing
matcher rule: `.c` is C99 and `.cpp` is C++17. C++17 is fixed so compiler defaults cannot change the result and every
target uses the same language baseline. The `port/include/` overlay comes before the locked PSP headers. Its integer,
pointer, size, varargs, limit, and floating-point types use the selected target's Clang builtins; declaration-only C
library headers let the freestanding compile parse standard calls without supplying a runtime implementation.

## Strict success

A source compiles for a target only when Clang exits zero and none of the fixed portability diagnostics below fires.
The warning groups are promoted to errors. Clang hard errors also fail even when they are outside this fixed list.

| Diagnostic or policy | What it catches |
| --- | --- |
| `int-to-pointer-cast` | Clang catches a non-constant integer-to-pointer cast when the integer type is narrower than the target pointer. Clang may suppress this warning for integer constant expressions, so `numeric-address` handles those separately. |
| `pointer-to-int-cast` | A pointer cast to an integer type narrower than the pointer. |
| `int-conversion` | An implicit incompatible pointer/integer conversion. |
| `incompatible-pointer-types` | Assignments, arguments, or returns using incompatible data pointer types. |
| `implicit-function-declaration` | A C call without a visible function declaration. |
| `implicit-int` | A declaration relying on C's obsolete implicit `int` rule. |
| `return-type` | A non-void function that can fall through without returning a value. |
| `shorten-64-to-32` | Implicit 64-to-32 bit integer narrowing on 64-bit targets only. |
| `pointer-integer-compare` | A comparison between pointer and integer operands. |
| `incompatible-function-pointer-types` | An assignment or argument passing incompatible function pointer types. |
| `numeric-address` | The AST detector finds a non-null integer constant expression converted to a pointer, including a value folded from arithmetic or an enum. It also finds module-range address constants used in pointer conversions or comparisons. |

The shared `tools/hstaddr.py` detector runs once per source with Clang's JSON AST for `x86_64-pc-windows-msvc`,
using that source's language, the same freestanding mode, host header overlay, and include paths as the compile check.
It recognizes C-style, C++ functional, `reinterpret_cast`, and implicit `IntegralToPointer` casts. Null pointer
constants such as `(T *)0` and `NULL` are excluded. The module-range check also catches an address constant inside a
non-constant integer-to-pointer expression or compared with a pointer value converted to an integer. Each finding
contains only its kind, line, and column; there is no source excerpt or numeric value. `hstport` retains a finding
count for every source in each report view and counts a source once under `numeric-address` in the first-failure
census.

Clang's `return-type-c-linkage` subdiagnostic is retained under the required `return-type` gate because it rejects
non-C-compatible return types crossing a C ABI boundary. Hard errors such as operator constraints and duplicate
definitions fail through Clang's exit status; they are reported by normalized reason with no source text. Other
warning groups are omitted from promotion because style, optimization, and target notes do not by themselves prove a
source portability defect; an actual compiler error still fails.

MWCC/MIPS-only constructs fail through a separate source policy even when Clang accepts or ignores them:

- Inline assembly is target instruction text and cannot be shared across these host architectures.
- MIPS register-bound variables name registers that do not exist on the host targets.
- `__attribute__` section assignments encode target-specific object and linker layout.
- MWCC optimization pragmas have no portable Clang semantics and can otherwise be silently ignored.
- MWCC/MIPS intrinsics have no equivalent host compiler contract.

## What the result proves

The run proves that the recorded source translation units pass the listed compiler checks for the named target triples
with the stated overlay and compiler versions. The overlay prevents the PSP headers' 32-bit `intptr_t` and related
typedefs from hiding pointer-width assumptions. The 64-bit targets expose non-constant integer-to-pointer and
pointer-to-integer casts, pointer/integer comparisons, and implicit 64-to-32-bit narrowing; explicit source assertions
about pointer width also evaluate against the target's actual compiler types. The AST detector separately rejects
fixed numeric addresses that the compiler may accept.

The result does not prove a Windows or Android executable can link or run. It does not validate a platform API layer,
PSP imports, runtime behavior, or equivalence to the original game. All five measured targets are little-endian, but
the check does not execute endian-sensitive code. Pointer size, alignment, structure layout, and plain `char`
signedness vary by target and are not compared with the PSP ABI. The platform layer must use fixed-width address and
serialization types, explicit signed or unsigned character types, and target-specific structure/alignment rules
where those differences matter.

## Measurement

The full measurement runs `python tools/hstport.py --parallel 4 --host-clang "C:\Program Files\LLVM\bin\clang.exe" --android-ndk "<ndk>\30.0.16248370" --write-doc`, which rewrites the block below from its reports (`--doc-only` rewrites it from the last reports without measuring). It is not part of a release, so the block shows the date of the last run.

<!-- hstport:begin measurement -->

The last full run, on 2026-12-26, analyzed and measured all 19,222 sources for all five targets and took 2,068.910 seconds (34 minutes 28.910 seconds), including 301.270 seconds (5 minutes 1.270 seconds) for the AST numeric-address scan. The detector reported 39 findings across 21 published sources.

| View | Sources | Compile all 5 | Code bytes | Compiling bytes | Byte progress |
| --- | ---: | ---: | ---: | ---: | ---: |
| Public | 15,968 | 11,967 | 5,391,232 | 2,834,376 | 52.574% |
| Private | 19,222 | 13,902 | 5,763,080 | 3,113,148 | 54.019% |

Per-target source counts are shown as `ok / fail`:

| Target | Public | Private |
| --- | ---: | ---: |
| `x86_64-pc-windows-msvc` | 11,971 / 3,997 | 13,906 / 5,316 |
| `i686-pc-windows-msvc` | 14,418 / 1,550 | 17,345 / 1,877 |
| `aarch64-linux-android24` | 12,145 / 3,823 | 14,082 / 5,140 |
| `armv7a-linux-androideabi24` | 14,412 / 1,556 | 17,339 / 1,883 |
| `x86_64-linux-android24` | 12,145 / 3,823 | 14,082 / 5,140 |

<!-- hstport:end -->

These figures can't be compared directly with those of 25 October 2026 (17.470 % public). Most of the rise comes from new
matches: 4,410 public sources are new since then, and the 2,978 of them that compile for all five targets have 1,653,200 of the
1,840,404 additional bytes. The numeric-address detector was also corrected on 26 October, because it had counted structure
offsets as addresses; how much of the rise that explains wasn't measured. The whole is smaller too, 5,391,232 bytes after
5,689,628, because matched sources that are held back are taken out of it, and the Windows compiler is newer.

The run used LLVM for the Windows targets and Android NDK r30 for Android:

| Targets | Compiler path | Version |
| --- | --- | --- |
| Windows x64 and x86 | `C:\Program Files\LLVM\bin\clang.exe` | `clang version 23.1.7 (https://github.com/llvm/llvm-project 6532c21545b74e8dbc62183785d397da73e2442e)` |
| Android arm64, armv7, and x64 | `<ndk>\30.0.16248370\toolchains\llvm\prebuilt\windows-x86_64\bin\clang.exe` | `Android (16134705, based on r574158c) clang version 21.0.0 (https://android.googlesource.com/toolchain/llvm-project 9f872551d3c681d06fd303b36f16ed5c274735eb)` |

The first-failure census counts each failing source once, at its first failing target. The complete sanitized reports in
ignored `try/port-report.json` and `try/port-private-report.json` retain each included source's numeric-address
finding count. Clang warning keys retain the emitted flag; `-Werror` reflects promotion.

Public census top ten:

| Census key | Sources | Portable remediation that preserves the PSP match |
| --- | ---: | --- |
| `-Werror,-Wint-to-pointer-cast` | 1,269 | Use `uintptr_t` for runtime integer-to-pointer conversions; name fixed addresses through their module symbols. |
| `mwcc-pragma` | 1,163 | Keep the optimization directive in the MWCC PSP build profile or behind an MWCC-only guard. |
| `-Werror,-Wpointer-to-int-cast` | 566 | Convert host pointers through `uintptr_t` and keep explicitly 32-bit PSP address fields at the PSP boundary. |
| `duplicate-definition` | 240 | Consolidate duplicate host declarations and retain target-specific PSP definitions behind the existing compiler branch. |
| `operator-arity` | 212 | Add a host-only standards-compliant overload adapter that delegates to the existing PSP implementation. |
| `-Werror,-Wreturn-type-c-linkage` | 210 | Use a C-compatible host adapter at the C-linkage boundary while leaving the PSP C++ path intact. |
| `-Werror,-Wshorten-64-to-32` | 114 | Make narrowing explicit at the PSP 32-bit address boundary and keep full-width host pointer values. |
| `compiler-error` | 87 | Errors without a class of their own. The ones looked at declare `(...)` with no named parameter in C: declare the real parameters. |
| `-Werror,-Wint-to-void-pointer-cast` | 50 | Use `uintptr_t` for runtime conversions and the module symbol for fixed addresses. |
| `-Werror,-Wvoid-pointer-to-int-cast` | 35 | Convert host pointers through `uintptr_t` and narrow only in an explicit PSP address adapter. |

Private census top ten:

| Census key | Sources | Portable remediation that preserves the PSP match |
| --- | ---: | --- |
| `-Werror,-Wint-to-pointer-cast` | 2,095 | Use `uintptr_t` for runtime integer-to-pointer conversions; name fixed addresses through their module symbols. |
| `mwcc-pragma` | 1,163 | Keep the optimization directive in the MWCC PSP build profile or behind an MWCC-only guard. |
| `-Werror,-Wpointer-to-int-cast` | 680 | Convert host pointers through `uintptr_t` and keep explicitly 32-bit PSP address fields at the PSP boundary. |
| `duplicate-definition` | 242 | Consolidate duplicate host declarations and retain target-specific PSP definitions behind the existing compiler branch. |
| `mips-inline-asm` | 238 | Give the function a plain C body for host builds; the assembly stays for the PSP build. None of the sources counted here is public. |
| `operator-arity` | 212 | Add a host-only standards-compliant overload adapter that delegates to the existing PSP implementation. |
| `-Werror,-Wreturn-type-c-linkage` | 210 | Use a C-compatible host adapter at the C-linkage boundary while leaving the PSP C++ path intact. |
| `-Werror,-Wshorten-64-to-32` | 128 | Make narrowing explicit at the PSP 32-bit address boundary and keep full-width host pointer values. |
| `compiler-error` | 87 | Errors without a class of their own. The ones looked at declare `(...)` with no named parameter in C: declare the real parameters. |
| `-Werror,-Wvoid-pointer-to-int-cast` | 73 | Convert host pointers through `uintptr_t` and narrow only in an explicit PSP address adapter. |

The reports are ignored local artifacts and are not part of repository history.
