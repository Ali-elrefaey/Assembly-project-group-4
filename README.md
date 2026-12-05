# CSCE 2303 Cortex-M0 ISS

## build

```
make
```

or without make:

```
g++ -std=c++17 -O2 -Wall -o iss A/*.cpp B/*.cpp C/*.cpp
```

## run

```
./iss [--disasm] [--trace FILE] [--max-instr N] [--seed N] [--cpu m0|m0plus] PROGRAM
```

PROGRAM is a `readelf -x` dump (or a raw `.bin` loaded at address 0).

## files

| file | owner | what |
| --- | --- | --- |
| `iss.h` | shared | types, opcode list, shared globals, prototypes |
| `A/dec.cpp` | Ali Elrefaey | decoder for all 43 instructions, `--disasm` listing (objdump style) |
| `A/ldst.cpp` | Ali Elrefaey | all loads and stores (word, halfword, byte, signed), PUSH, POP, LDM, STM |
| `B/alu.cpp` | Aly Taha | arithmetic, logic, shifts, flags, compares, ADR, extends, REV, branches, BL, BX, BLX |
| `C/mem.cpp` | Sandra Fraige | memory map, faults, dump loader, reset |
| `C/svc.cpp` | Sandra Fraige | all SVC services (EXIT, PUTCHAR, PUTS, PUTINT, PUTHEX, GETCHAR, GETINT, READ, WRITE, INSTRET, CYCLES, RAND, DUMP_REGS, DUMP_MEM, TRACE_ON, TRACE_OFF) |
| `C/main.cpp` | Sandra Fraige | command line, fetch loop, trace, cycle counting |
| `tests/` | all | our test programs: `a_*` Ali, `b_*` Aly, `c_*` Sandra, expected results from refiss |
| `programs/` | all | CP1 Thumb programs: gcd (Ali), divide (Aly), range (Sandra), with RARS original, dump, objdump, input, expected output |
| `programs/cpi`, `programs/cpi_m0plus` | Ali Elrefaey | cycles demo: runs the four hand Thumb comparison functions and prints instructions, cycles and CPI (same program, `--cpu m0` and `--cpu m0plus`) |
| `programs/rand_sort` | Sandra Fraige | debug aids demo: fills an array with RAND, DUMP_MEM, sorts with only the sort traced, DUMP_MEM again |
| `compare/` | all | comparison study: hand Thumb (`thumb.s`), hand RV32I (`rv32i.s`), C (`func.c`) and GCC output for strlen, bsort, fib, sum64; `measure.py`; `REPORT.md` / `REPORT.pdf` |

## tests

```
python3 path/to/public-tests/run_tests.py --iss ./iss cp1 cp2 cp3
python3 tests/run_tests.py --iss ./iss .
python3 programs/run_tests.py --iss ./iss .
```

Demos:

```
./iss --cpu m0 programs/cpi/prog.dump
./iss --cpu m0plus programs/cpi/prog.dump
./iss --trace sort.trace programs/rand_sort/prog.dump
```

Comparison numbers (needs arm-none-eabi-gcc, riscv-none-elf-gcc, Java and rars.jar):

```
cd compare
ARM=/path/arm-none-eabi- RV=/path/riscv-none-elf- RARS=/path/rars.jar ISS=../iss BUILD=/path/tools/build_dump.py python3 measure.py
```

## status

Everything is done: all 43 instructions, all faults, all Core services, and both extensions
(cycle counting with the M0 and M0+ models, and the debugging aids TRACE_ON, TRACE_OFF, DUMP_MEM, RAND).
All public tests (cp1, cp2, cp3, final) pass, plus our 13 tests and 6 programs.
