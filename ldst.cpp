#include "../iss.h"

bool ldst()
{
    int d = I.d, k = 0;
    u32 a, v[16] = {};

    switch (I.op) {
    case LDRL: r[d] = rd(I.t, 4); break;
    case LDR: r[d] = rd(r[I.n] + r[I.m], 4); break;
    case STR: wr(r[I.n] + r[I.m], r[d], 4); break;
    case LDRI: case LDRSP: r[d] = rd(r[I.n] + I.imm, 4); break;
    case STRI: case STRSP: wr(r[I.n] + I.imm, r[d], 4); break;
    case PUSH:
        for (int i = 0; i < 16; i++) k += I.l >> i & 1;
        a = r[13] - 4 * k;
        for (int i = 0; i < 15; i++)
            if (I.l >> i & 1) { wr(a, r[i], 4); a += 4; }
        r[13] -= 4 * k;
        break;
    case POP:
        a = r[13];
        for (int i = 0; i < 16; i++)
            if (I.l >> i & 1) { v[i] = rd(a, 4); a += 4; }
        if (I.l >> 15 && !(v[15] & 1)) fault("INVSTATE");
        for (int i = 0; i < 15; i++)
            if (I.l >> i & 1) r[i] = v[i];
        r[13] = a;
        if (I.l >> 15) nx = v[15] & ~1u;
        break;
    default: return false;
    }
    return true;
}
