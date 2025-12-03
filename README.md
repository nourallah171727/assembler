# TinyAssembler

TinyAssembler is a small teaching project that assembles a restricted subset of RV32I-style assembly into 32-bit machine code. It is based on a university assignment focused on safe C programming and clear command-line interaction rather than performance tuning.

## Project scope
- **Instruction format:** `NAME ARG1 [, ARG2] [, ARG3]` with support for registers `x0`–`x31` and non-negative immediates in binary (`0b`), hexadecimal (`0x`), or decimal.
- **Supported instructions:** arithmetic/logical (`add`, `sub`, `and`, `or`, `not`, `inc`), memory (`ld`, `sd`), branches (`beq`, `bne`, `blt`, `bgt`), jump (`j`), and load-immediate (`li`).
- **Comments & whitespace:** `#` starts a comment to end-of-line; blank lines and extra whitespace are ignored.
- **Output:** Each instruction is encoded as a 32-bit value and written as a binary string (one per line) to the chosen output file.

## Building
The project ships with a simple `Makefile` that builds the CLI assembler from `main.c` and `assembler.c`.

```bash
# Debug build (default)
make
# or explicitly
make debug

# Optimized release build
make release

# Remove the built binary
target=assembler
make clean
```

The resulting executable is named `assembler` and is placed in the repository root.

## CLI usage
```
./assembler [-h] [-o <file>] <input.asm>
```

- `-h`, `--help` – show the short usage description.
- `-o <file>`, `--output <file>` – path for the generated machine code file (default: `a.out`).
- `<input.asm>` – required path to the assembly source to translate.

Example:

```bash
./assembler -o program.out code.asm
```

The input file is loaded, assembled twice (first pass to determine instruction count, second pass to emit code), and the encoded instructions are written to the output file.

## Assembly rules
- **Registers:** must be specified as `x0`–`x31`; aliases are not supported.
- **Immediates:** must fit the instruction’s expected width (12 bits for branch offsets, 20 bits for `li`). Values outside range or malformed tokens cause the assembler to exit with code 1.
- **Encoding:**
  - R-type operations use opcode `0110011` with the appropriate `funct` field.
  - Branches use B-type layout: the immediate is split between bits `[31:25]` and `[11:7]`.
  - `li` uses a U-type layout with the 20-bit immediate placed in bits `[31:12]`.
- **Error handling:** Unsupported instructions, invalid registers/immediates, malformed lines, or inaccessible files terminate the program with exit code 1.

## Repository layout
- `assembler.c` – instruction parsing and encoding logic.
- `assembler.h` – shared types and function declarations.
- `main.c` – CLI, file handling, and writing binary output strings.
- `code.asm` – example input program.
- `Makefile` – build targets for the assembler.

## Assignment background
This implementation follows the structure described in the accompanying university assignment, emphasizing:
- robust command-line parsing via `getopt_long`,
- clear validation of inputs and files before use,
- dynamic allocation of the output buffer based on a preliminary assembly pass,
- straightforward communication of failures through exit code 1.

