#include "../iss.h"

bool ldst()
{
    int d = I.d, n = I.n, k = 0;
    u32 a, v[16] = {};

    switch (I.op) {
        case LDRL: r[d] = rd(I.t, 4); break;
        case LDR: r[d] = rd(r[n] + r[I.m], 4); break;
        case LDRH: r[d] = rd(r[n] + r[I.m], 2); break;
        case LDRB: r[d] = rd(r[n] + r[I.m], 1); break;
        case LDRSH: r[d] = (int16_t)rd(r[n] + r[I.m], 2); break;
        case LDRSB: r[d] = (int8_t)rd(r[n] + r[I.m], 1); break;
        case STR: wr(r[n] + r[I.m], r[d], 4); break;
        case STRH: wr(r[n] + r[I.m], r[d], 2); break;
        case STRB: wr(r[n] + r[I.m], r[d], 1); break;
        case LDRI: case LDRSP: r[d] = rd(r[n] + I.imm, 4); break;
        case LDRHI: r[d] = rd(r[n] + I.imm, 2); break;
        case LDRBI: r[d] = rd(r[n] + I.imm, 1); break;
        case STRI: case STRSP: wr(r[n] + I.imm, r[d], 4); break;
        case STRHI: wr(r[n] + I.imm, r[d], 2); break;
        case STRBI: wr(r[n] + I.imm, r[d], 1); break;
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
            if (I.l >> 15) { nx = v[15] & ~1u; tb = true; }
            break;
        case STM:
            a = r[n];
            for (int i = 0; i < 8; i++)
                if (I.l >> i & 1) { wr(a, r[i], 4); a += 4; }
            r[n] = a;
            break;
        case LDM:
            a = r[n];
            for (int i = 0; i < 8; i++)
                if (I.l >> i & 1) { v[i] = rd(a, 4); a += 4; }
            for (int i = 0; i < 8; i++)
                if (I.l >> i & 1) r[i] = v[i];
            if (!(I.l >> n & 1)) r[n] = a;
            break;
        default: return false;
    }
    return true;
}
