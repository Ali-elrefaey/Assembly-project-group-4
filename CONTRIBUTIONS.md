# Contributions

## CP1 / CP2

**Ali Elrefaey (A)**
- decoder and disassembler (`A/dec.cpp`)
- word loads/stores, PUSH, POP (`A/ldst.cpp`)
- CP1 program: `programs/gcd`

**Aly Taha (B)**
- arithmetic, logic, shifts, flags, compares (`B/alu.cpp`)
- conditional and unconditional branches, BL, BX (`B/alu.cpp`)
- CP1 program: `programs/divide`

**Sandra Fraige (C)**
- memory map, faults, dump loader, reset (`C/mem.cpp`)
- console SVC services (`C/svc.cpp`)
- command line, fetch loop, trace (`C/main.cpp`)
- CP1 program: `programs/range`

## CP3

**Ali Elrefaey (A)**
- halfword, byte and signed loads/stores, LDM, STM (`A/ldst.cpp`)
- tests: `a_ldm_base_in_list`, `a_bytes_signs`, `a_push_pop_order`, `a_fault_unaligned_ldrh`

**Aly Taha (B)**
- ADR, BLX, SXTB, SXTH, UXTB, UXTH, REV (`B/alu.cpp`)
- tests: `b_carry_wrap`, `b_overflow`, `b_shift_amounts`, `b_fnptr_blx`

**Sandra Fraige (C)**
- READ, WRITE, INSTRET, DUMP_REGS services (`C/svc.cpp`)
- tests: `c_read_write`, `c_getint_edges`, `c_fault_rom_write`, `c_fault_bad_svc`, `c_fault_reset`

## Final

**Ali Elrefaey (A)**
- POP of `pc` marks a taken branch for the cycle count (`A/ldst.cpp`)
- comparison programs: strlen and sum64 (`compare/strlen`, `compare/sum64`)
- cycles demo (`programs/cpi`, `programs/cpi_m0plus`)

**Aly Taha (B)**
- taken branches (B, B<cond>, BL, BX, BLX, writes to `pc`) marked for the cycle count (`B/alu.cpp`)
- comparison programs: bsort and fib (`compare/bsort`, `compare/fib`)

**Sandra Fraige (C)**
- CYCLES, RAND, DUMP_MEM, TRACE_ON, TRACE_OFF services (`C/svc.cpp`)
- cycle counting in the fetch loop, data access count in `rd`/`wr` (`C/main.cpp`, `C/mem.cpp`)
- debug aids demo (`programs/rand_sort`)
- measurement script (`compare/measure.py`)

**All three**
- comparison report (`compare/REPORT.md`, `compare/REPORT.pdf`)
