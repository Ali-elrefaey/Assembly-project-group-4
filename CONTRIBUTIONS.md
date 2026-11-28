Contributions
CP1 / CP2
Ali Elrefaey (A)
decoder and disassembler (`A/dec.cpp`)
word loads/stores, PUSH, POP (`A/ldst.cpp`)
CP1 program: `programs/gcd`
Aly Taha (B)
arithmetic, logic, shifts, flags, compares (`B/alu.cpp`)
conditional and unconditional branches, BL, BX (`B/alu.cpp`)
CP1 program: `programs/divide`
Sandra Fraige (C)
memory map, faults, dump loader, reset (`C/mem.cpp`)
console SVC services (`C/svc.cpp`)
command line, fetch loop, trace (`C/main.cpp`)
CP1 program: `programs/range`# Contributions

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


CP3
Ali Elrefaey (A)
halfword, byte and signed loads/stores, LDM, STM (`A/ldst.cpp`)
tests: `a_ldm_base_in_list`, `a_bytes_signs`, `a_push_pop_order`, `a_fault_unaligned_ldrh`
Aly Taha (B)
ADR, BLX, SXTB, SXTH, UXTB, UXTH, REV (`B/alu.cpp`)
tests: `b_carry_wrap`, `b_overflow`, `b_shift_amounts`, `b_fnptr_blx`
Sandra Fraige (C)
READ, WRITE, INSTRET, DUMP_REGS services (`C/svc.cpp`)
tests: `c_read_write`, `c_getint_edges`, `c_fault_rom_write`, `c_fault_bad_svc`, `c_fault_reset`
