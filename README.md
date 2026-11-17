# CSCE 2303 Cortex-M0 ISS

## build

```
make
```

or without make:

```
g++ -O2 -Wall -o iss A/*.cpp B/*.cpp C/*.cpp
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
| `A/ldst.cpp` | Ali Elrefaey | word loads and stores, PUSH, POP |
| `B/alu.cpp` | Aly Taha | arithmetic, logic, shifts, flags, compares, branches, BL, BX |
| `C/mem.cpp` | Sandra Fraige | memory map, faults, dump loader, reset |
| `C/svc.cpp` | Sandra Fraige | SVC services (EXIT, PUTCHAR, PUTS, PUTINT, PUTHEX, GETCHAR, GETINT) |
| `C/main.cpp` | Sandra Fraige | command line, fetch loop, trace |
| `programs/` | all | CP1 Thumb programs: gcd (Ali), divide (Aly), range (Sandra), with RARS original, dump, objdump, input, expected output |

## tests

```
python3 path/to/public-tests/run_tests.py --iss ./iss cp1 cp2
python3 programs/run_tests.py --iss ./iss .
```

## status

CP1 and CP2 done. Not done yet (CP3): ADR, BLX, byte/halfword loads and stores,
LDM/STM, SXTB/SXTH/UXTB/UXTH/REV, services READ, WRITE, INSTRET, DUMP_REGS.
These currently raise `FAULT UNDEFINED`.
