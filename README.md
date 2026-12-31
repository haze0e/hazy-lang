# Hazy Lang

A tree-walk interpreter for a Lox-like dynamically typed scripting language, written from scratch in C++23 with zero external dependencies.

## Features

- **Lexical Scanner** (`src/scanner.cpp`, `src/tokens.hpp`): Tokenizes operators, literals (strings with multiline support, integers and floats), identifiers, reserved keywords, and single-line `//` comments with line tracking.
- **Recursive-Descent Parser** (`src/Parser.hpp`): Parses expressions, operator precedence, grouping, declarations, and statements into an AST.
- **Tree-Walk Evaluator** (`src/evaluate.hpp`): Visitor-based AST evaluator with dynamic typing (`double`, `bool`, `string`, `nil`) and runtime type checks.
- **Variables & Lexical Scoping** (`src/environment.hpp`, `src/statement.hpp`): Supports variable declarations (`var`), re-assignment, nested `{ ... }` blocks, and shadowed variables via chained environments.
- **Structured Error Reporting** (`src/RuntimeError.hpp`): Reports lexical/syntax errors with exit code `65` and runtime errors with line numbers and exit code `70`.

## Architecture

```
Source (.lox)
   │
   ▼
Scanner (tokenize)  ──► Token stream
   │
   ▼
Parser  (parse)     ──► Expression / Statement AST
   │
   ▼
Evaluator (run)     ──► Output & Environment chain
```

| File | Responsibility |
| :--- | :--- |
| `src/main.cpp` | CLI entry point (`tokenize`, `parse`, `evaluate`, `run`) |
| `src/tokens.hpp` | Token enum, formatting helpers, and keyword table |
| `src/scanner.hpp` / `src/scanner.cpp` | Single-pass lexer with error tracking |
| `src/Expr.hpp` | Expression AST nodes and `ExprVisitor` interface |
| `src/statement.hpp` | Statement AST nodes (`VarStmt`, `PrintStmt`, `BlockStmt`, `ExpressionStmt`) |
| `src/Parser.hpp` | Recursive-descent parser |
| `src/environment.hpp` | Scoped symbol table with parent environment chaining |
| `src/evaluate.hpp` | Visitor-based AST evaluator |
| `src/RuntimeError.hpp` | Runtime error type carrying the offending token |

## Building & Testing

Requires CMake 3.13+ and a C++23-capable compiler (`g++` or `clang++`). No third-party libraries are needed.

```bash
git clone https://github.com/haze0e/hazy-lang.git
cd hazy-lang

cmake -B build
cmake --build build

# Run smoke tests
ctest --test-dir build --output-on-failure
```

## Usage

```bash
./build/hazy <tokenize|parse|evaluate|run> <filename>
```

### Example: Nested Lexical Scoping

Running the included [`examples/scoping.lox`](examples/scoping.lox):

```bash
./build/hazy run examples/scoping.lox
```

```text
inner a
outer b
global c
outer a
outer b
global c
global a
global b
global c
```

### Example: Expressions, Strings, and Assignment

```lox
print 5 + 10 * 2;      // 25
print 5 > 3 == true;   // true
print "Hello " + "World!"; // Hello World!

var a = 10;
a = a * 2 + 5;
print a;               // 25
```

## Current Status & Roadmap

**Implemented**
- Scanning, parsing, and evaluating literals, unary/binary arithmetic, comparisons, equality, and grouping
- `var` declarations, assignment, `print` statements, and nested lexical block scoping
- Runtime type checking and exit-code conventions (`65` parse/lex, `70` runtime)

**Planned (Not Yet Implemented)**
- Logical operators (`and`, `or`) and control flow (`if`/`else`, `while`, `for`)
- Functions, closures, and `return` statements
- Classes and methods
- Bytecode compiler / stack-based VM

## Acknowledgements

Follows the [Lox](https://craftinginterpreters.com/the-lox-language.html) language design from *Crafting Interpreters* by Robert Nystrom and was originally started as part of the CodeCrafters "Build Your Own Interpreter" track.

## License

[MIT](LICENSE)
