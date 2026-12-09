# popcount32 - beat gcc (aly taha)

thumb.s is my hand written version of popcount32 from func.c. c_thumb.s is what gcc 13.2.1 gives with -O2 (-mcpu=cortex-m0 -mthumb -O2 -ffreestanding -fno-builtin).

## results

over the 10 inputs in the test:

- instructions executed: mine 661, gcc 1089
- size (.text): mine 20 bytes, gcc 24 bytes

per input:

| input | count | mine | gcc |
|---|---|---|---|
| 0x00000000 | 0 | 7 | 5 |
| 0x00000001 | 1 | 7 | 11 |
| 0x00000006 | 2 | 13 | 21 |
| 0x0000f0f0 | 8 | 52 | 86 |
| 0x12345678 | 13 | 91 | 151 |
| 0x80000000 | 1 | 100 | 166 |
| 0x7fffffff | 31 | 97 | 161 |
| 0xaaaaaaaa | 16 | 100 | 166 |
| 0xffffffff | 32 | 100 | 166 |
| 0x2303aced | 15 | 94 | 156 |

gcc is only faster when x is 0 since it checks for 0 before the loop.

## how it works

gcc's loop is 5 instructions per bit, mine is 3. lsrs shifts the bit into c, adcs r1, r2 (r2 is 0) adds c to the count, bne loops. the first lsrs is before the loop and the last adcs is after it so bne always gets z from lsrs.

## how i measured

the programs in measure/ call the function on each input and read instret (svc 0x30) before and after, then print the difference and the result.

null.s does the same thing but the function is just bx lr. it prints 6 for every call, 1 is the bx lr so the measuring itself costs 5. so for hand and gcc, instructions = printed number - 5.

to run it build hand.s, gcc.s and null.s with the compiler explorer thumb template and run each dump with ./iss. the outputs are in the .out files.