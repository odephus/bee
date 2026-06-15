# 🐝 Bee Lang (v0.0.1)

An Esoteric Programming Language that buzzes straight into Windows executable binaries! `Bee Lang` is a fast, lightweight, and fun **Source-to-Source Compiler (Transpiler)** written entirely in pure C. It translates bee-themed buzzing syntax into standard C code and automatically compiles it into a standalone `.exe` using GCC.

## 🛠️ System Architecture

The compilation process consists of two main stages before triggering the host compiler:

1. **Lexical Analysis (Lexer):** Scans the `.bee` source file character by character and groups them into meaningful tokens.
2. **Syntax Analysis & Code Generation (Parser):** Analyzes the token streams, automatically injects essential C standard libraries (`<stdio.h>`, `<stdbool.h>`, `<stdlib.h>`), appends a hidden Windows console persistence command (`system("pause")`), and pipes it directly into the native GCC compiler.

## 🍯 Bee Lang Syntax Dictionary

| Bee Keyword | C Equivalent | Description |
| :--- | :--- | :--- |
| `buzzz` | `int main() {` | Kovan Start (Main Function Entry) |
| `buuzz` | `return 0; }` | Kovan Exit (Program Termination) |
| `bz` | `{` | Honeycomb Cell Open (Block Start) |
| `zb` | `}` | Honeycomb Cell Close (Block End) |
| `;` | `;` | Bee Stinger (Statement Terminator) |
| `bazz` | `int` | Integer Type |
| `bazzz` | `float` | Float Type |
| `bbazz` | `char*` | String Type |
| `bozz` | `bool` | Boolean Type |
| `baaz` | `=` | Assignment Operator |
| `bzz` | `if` | Conditional If |
| `bzzz` | `else if` | Conditional Else If |
| `zbbb` | `else` | Conditional Else |
| `vozz` | `while` | While Loop |
| `voz` | `for` | For Loop |
| `zov` | `break` | Loop Break |
| `buzz` | `printf` | Drone Print to Console |

## 🚀 Quick Start (Windows PowerShell)

### 1. Building the Compiler
Clone the repository, navigate to the root directory, and compile the compiler using GCC:
```bash
gcc src/main.c src/lexer.c src/parser.c -o bee_compiler
