> **AI disclosure:** Much of this project was written with AI assistance,
> including AI-generated code. PicoHaskell is experimental and can miscompile
> programs. Review the generated C and check results independently before
> relying on them.

# PicoHaskell

PicoHaskell (`phs`) compiles a subset of Haskell to C99. It's written in
Haskell and can compile itself. The [bootstrap C file](bootstrap/phs.c)
contains the compiler, runtime and bundled library, so you can build `phs`
with just a C toolchain.

## Build

Run these commands from the repository root. The build driver expects a
GCC-compatible command line and Windows or POSIX system APIs.

**Unix:**

```sh
cc -std=c99 build.c -o build
./build
./phs --version
```

**Windows (PowerShell with MinGW GCC):**

```powershell
gcc -std=c99 build.c -o build.exe
./build.exe
./phs.exe --version
```

The default build uses only [`build.c`](build.c) and `bootstrap/phs.c`.
The driver accepts `CC`, `CFLAGS`, `STACK_FLAGS` and `LDLIBS` overrides.
You can also compile the bootstrap directly:

```sh
# Unix
cc -std=c99 -Os bootstrap/phs.c -lm -o phs
```

```powershell
# MinGW: reserve stack space for large programs, including the compiler.
gcc -std=c99 -Os -s '-Wl,--stack,1073741824' bootstrap/phs.c -o phs.exe
```

## Compile a program

Save this as `Hello.hs`:

```haskell
module Main where

main :: IO ()
main = putStrLn "Hello from PicoHaskell!"
```

```sh
./phs Hello.hs -o hello
./hello
```

On Windows, run `./phs.exe Hello.hs -o hello.exe` and `./hello.exe`.
You can put `phs` on your `PATH` and run it from any project directory.
It uses `CC` to build executables (default: `cc` on Unix, `gcc` on
Windows). To inspect the generated C, use `phs --emit-c Hello.hs -o hello.c`.
The output includes the runtime. `--no-opt` skips optional optimizations,
`-i DIR` adds a source directory, and `--help` lists all options.

For repeated builds, run `./build runtime` and set `PHS_RTS_OBJECT`
to the absolute path of `phs-rt.o`. PicoHaskell will link that object
instead of recompiling the runtime. Rebuild it after runtime changes.
Use `--emit-module` to write just the C that links against this object.

## Compatibility

The supported subset includes lazy evaluation, modules, algebraic data
types, pattern matching and some type classes. The parser also accepts
tuple sections, `\case`, multi-argument `\cases`, Unicode identifiers and
arrows, binary integers, numeric separators and hexadecimal floating-point
literals. These syntax extensions are available without a language flag.

Class inference, deriving, numeric conversions, `Read`, CPP and the C FFI
have limitations. For
example, `Word8` is represented as `Int`. Concurrency is cooperative and
asynchronous exceptions are unsupported. Packages that depend on the full
GHC libraries or Template Haskell may require changes.

## Read one program through the compiler

Start in [`src/Main.hs`](src/Main.hs) at `compileFile`. Follow `main` from
the example above through these calls. Compiler modules live in
[`src/PicoHaskell/`](src/PicoHaskell/).

| Call | What to look for |
| --- | --- |
| `parseSource` | `Lex.hs` inserts layout tokens. `Parse.hs` builds the syntax tree in `Ast.hs`, keeping source spans for errors. |
| `loadUnit` → `linkUnit` | `Link.hs` loads imports before their users. `Fixity.hs` resolves operators, records and `do`. `Ren.hs` gives each binding a unique name. |
| `inferUnit` → `specializeUses` | `Type.hs` checks mutually recursive bindings together. `Specialize.hs` replaces overloaded operations with concrete implementations or dictionary arguments. |
| `finishProgram` → `desugarModule` | `Core.hs` turns equations and patterns into a smaller expression language. `closureConvertWith` makes each function's captured variables explicit. |
| `emitModule` → `writeProgram` | `Emit.hs` checks the reachable C entries before the driver opens the output. `Main.hs` writes the runtime and entries in fragments. [`rt/phs.h`](rt/phs.h) defines the entry layout. [`rt/rt.c`](rt/rt.c) evaluates lazy values and runs IO. |

For a first read, follow `--no-opt`. In optimized mode `EGraph.hs` compares
equivalent expressions within one lexical scope. For example, it can pass
fields straight from a small producer to a `case` branch, keeping strict
fields in order and lazy fields shared. `Demand.hs` tracks the first
argument a call must evaluate. `Static.hs` proposes specialized calls for
known functions and concrete instances. `Worker.hs` checks when integer
functions can pass unboxed values directly to each other. Some loops can
also check the identity of a runtime-selected callback and use its scalar
entry. `Kernel.hs` handles explicit strict loops, and `Fusion.hs` checks
when a producer and consumer can share a loop. For example, a strict fold
over `filter` can skip rejected elements without building a second list.
The same rules apply to `Data.List.foldl'` when the compiler can prove
that the initial accumulator will be evaluated in the right order.
When the step needs both `Int` arguments in a known order, the runtime can
keep the accumulator unboxed from the first accepted element onward.
For a directly consumed recursive list, the optimizer can also move the
fold into the producer's loop and avoid allocating the input list itself.
For example, `sum (map score (B.unpack bytes))` with an `Int` result can
read the bytes of a `ByteString` slice directly. The same optimization
reads Unicode characters from `Text`. It also applies to filtered counts
and strict left folds, keeping mapped values lazy if the step can ignore them.

Three rules explain much of the code:

* A `Pass s a` runs on state `s` and returns either an error or a value and
  updated state. A failed parser alternative can retry from the original input.
* Inference may discover a helper needs a dictionary after checking its body.
  `Link.inferPass` repeats with those extra arguments and the same fresh-name
  supply, so callers and definitions agree.
* Allocating can move every heap object. Generated C keeps live values in
  `UHS_FRAME` slots. `UHS_PACK` reads those slots after allocating a node.
  A pattern match can cache the constructor tag across guards, but must
  reload the node from its slot before reading fields.

## Change the compiler

Edit [`src/`](src/), [`lib/base/`](lib/base/) or [`rt/`](rt/). Register
new bundled library modules in the manifest in `build.c`. `./build sources`
embeds the runtime and library in `bin/generated/PicoHaskell/Runtime.hs`.
Both `regen` and `verify` generate this file automatically. The Unicode
tables ship in `rt/unicode.h`; [`rt/gen-chars.hs`](rt/gen-chars.hs) is
only needed to update them.

For runtime development, `PHS_HOME` can point to a checkout to read
its `rt/` files instead of the embedded copies. Unset it for bootstrapping.

```sh
./build regen
./build verify
./build
```

`regen` compiles the previous C seed, then uses that compiler to build
`src/Main.hs` and its imports. Each generation compiles the same sources.
The driver replaces `bootstrap/phs.c` only after two consecutive C
outputs match, allowing for CRLF line endings. `verify` checks that the
current seed reproduces itself without replacing it. This checks build
reproducibility; it doesn't establish correctness for other programs.
The last `./build` builds the new `phs` executable.
