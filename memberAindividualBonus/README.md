# popcount32 bonus - Ali Elrefaey

My version is in pop.s. I used the x & (x - 1) trick, it clears the lowest 1 bit each time, so my loop only runs once for each 1 bit. GCC's loop goes through every bit. I also don't need a cmp because ands already sets the Z flag.

Size: mine is 16 bytes, gcc -O2 is 24 bytes.

Instructions:

| x | mine | gcc |
|---|---|---|
| 0x00000000 | 3 | 5 |
| 0x00000001 | 8 | 11 |
| 0x80000000 | 8 | 166 |
| 0xFFFFFFFF | 132 | 166 |
| 0x12345678 | 56 | 151 |
| 0x0000FFFF | 68 | 86 |

Mine is 4 + 4 * (number of 1 bits), gcc is 6 + 5 * (position of the highest 1 bit), so mine is always less.

To check:

```
arm-none-eabi-gcc -mcpu=cortex-m0 -mthumb -c -x assembler pop.s -o pop.o
arm-none-eabi-gcc -mcpu=cortex-m0 -mthumb -O2 -ffreestanding -fno-builtin -c gcc_pop.c -o gcc_pop.o
arm-none-eabi-readelf -SW pop.o gcc_pop.o
python3 tools/build_dump.py prog.s
./iss prog.dump
```

prog.s runs both versions on the same inputs and prints x, result, instructions and cycles for mine then gcc. It uses INSTRET before and after each call and subtracts the overhead of the measuring code.
