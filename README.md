# ArnoldCC
## About ArnoldCC
ArnoldCC is a compiler for [ArnoldC](https://lhartikk.github.io/ArnoldC/) written in [LLVM](https://llvm.org)-focused C++, [flex](https://github.com/westes/flex) & [bison](https://www.gnu.org/software/bison/).

The idea behind this project was to write a "decent" ArnoldC compiler by writing the least lines of code possible (while still having acceptably clean code).

## Compiling ArnoldC Programs
Once `arnoldcc` has been compiled (by running `make`), the Makefile provides a target for compiling a program, given its source in a .arnoldc file.

`arnoldcc` produces an object file, which is then passed to the C compiler along with ArnoldTime to be linked into a proper ELF.

## Compilation Dependencies
- A Linux-based system (may also work on UNIX-based systems)
- GNU Make, GNU Find
- GNU Binutils (for ArnoldTime)
- LLVM 18 (may also work with other versions)
- Clang++
- Flex, GNU Bison

Commandline for Debian-based distros:
`apt install make findutils binutils llvm-18-dev clang-18 flex bison`

## ArnoldTime
ArnoldTime is the runtime required by ArnoldC to run on top of Linux.
It handles IO and program initialization.

Currently, ArnoldTime is implemented for the following architectures:
- x86_64
- i686

For unimplemented architectures, ArnoldTime runs on top of the C standard library and runtime.

## TODO
- Write a more detailed ArnoldC specification
- Add unit tests
- Implement ACC (wrapper for cpp, arnoldcc & ld)