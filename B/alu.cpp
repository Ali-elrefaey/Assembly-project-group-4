#include "../iss.h"

//tb = true marks a taken branch, step() adds the penalty (m0 +2, m0+ +1)

void nz(u32 x)
{
    N = x >> 31;
    Z = x == 0;
}

u32 addc(u32 a, u32 b, int c)
{
    uint64_t s = (uint64_t)a + b + c;
    u32 x = s;
    nz(x);
    C = s >> 32;
    V = ((a ^ x) & (b ^ x)) >> 31;
    return x;
}

u32 lsl(u32 x, u32 n)
{
    if (n==0) return x;
    if (n < 32) { C = x >> (32 - n) & 1; return x << n; }
    C = n == 32 ? x & 1 : 0;
    return 0;
}

u32 lsr(u32 x, u32 n)
{
    if (n==0) return x;
    if (n < 32) { C = x >> (n - 1) & 1; return x >> n; }
    C = n == 32 ? x >> 31 : 0;
    return 0;
}

u32 asr(u32 x, u32 n)
{
    if (n==0) return x;
    if (n < 32) { C = x >> (n - 1) & 1; return (int)x >> n; }
    C = x >> 31;
    if(C==1) return 0xffffffff;
    return 0;
}

u32 ror(u32 x, u32 n)
{
    if (n==0) return x;
    n = n%32;
    if (n!=0) x = x >> n | x << (32 - n);
    C = x >> 31;
    return x;
}

bool cond(int c)
{
    switch (c) {
    case 0: return Z;
    case 1: return !Z;
    case 2: return C;
    case 3: return !C;
    case 4: return N;
    case 5: return !N;
    case 6: return V;
    case 7: return !V;
    case 8: return C && !Z;
    case 9: return !C || Z;
    case 10: return N == V;
    case 11: return N != V;
    case 12: return !Z && N == V;
    default: return Z || N != V;
    }
}

u32 get(int i)
{
    if(i == 15) return r[15] + 4;
    return r[i];
}

void put(int i, u32 v)
{
    if (i == 15) { nx = v & ~1u; tb = true; } //pc = jump, bit 0 ignore; final: tb = taken branch for cycle count
    else if (i == 13) r[13] = v & ~3u;
    else r[i] = v;
}

bool alu()
{
    int d = I.d;
    u32 x = r[I.n], y = r[I.m], t;

    switch (I.op) {
    case LSLI: r[d] = lsl(y, I.imm); nz(r[d]); break;
    case LSRI: r[d] = lsr(y, I.imm); nz(r[d]); break;
    case ASRI: r[d] = asr(y, I.imm); nz(r[d]); break;
    case ADDR: r[d] = addc(x, y, 0); break;
    case SUBR: r[d] = addc(x, ~y, 1); break;
    case ADD3: case ADD8: r[d] = addc(x, I.imm, 0); break;
    case SUB3: case SUB8: r[d] = addc(x, ~I.imm, 1); break;
    case MOVI: r[d] = I.imm; nz(r[d]); break;
    case CMPI: addc(x, ~I.imm, 1); break;
    case AND: r[d] = x & y; nz(r[d]); break;
    case EOR: r[d] = x ^ y; nz(r[d]); break;
    case LSL: r[d] = lsl(x, y & 255); nz(r[d]); break;
    case LSR: r[d] = lsr(x, y & 255); nz(r[d]); break;
    case ASR: r[d] = asr(x, y & 255); nz(r[d]); break;
    case ADC: r[d] = addc(x, y, C); break;
    case SBC: r[d] = addc(x, ~y, C); break;
    case ROR: r[d] = ror(x, y & 255); nz(r[d]); break;
    case TST: nz(x & y); break;
    case RSB: r[d] = addc(~y, 0, 1); break;
    case CMP: addc(x, ~y, 1); break;
    case CMN: addc(x, y, 0); break;
    case ORR: r[d] = x | y; nz(r[d]); break;
    case MUL: r[d] = x * y; nz(r[d]); break;
    case BIC: r[d] = x & ~y; nz(r[d]); break;
    case MVN: r[d] = ~y; nz(r[d]); break;
    case ADDH: put(d, get(I.n) + get(I.m)); break;
    case CMPH: addc(get(I.n), ~get(I.m), 1); break;
    case MOVH: put(d, get(I.m)); break;
    case BX:
        t = get(I.m);
        if (!(t & 1)) fault("INVSTATE");
        nx = t & ~1u;
        tb = true; //f, cycle count
        break;
    case BLX:
        t = get(I.m);
        if ((t & 1)==0) fault("INVSTATE");
        r[14] = (r[15] + 2) | 1;
        nx = t & ~1u;
        tb = true; //f, cycle count
        break;
    case ADR: r[d] = I.t; break;
    case SXTH: r[d] = (int16_t)y; break;
    case SXTB: r[d] = (int8_t)y; break;
    case UXTH: r[d] = y & 0xffff; break;
    case UXTB: r[d] = y & 0xff; break;
    case REV: r[d] = y >> 24 | (y >> 8 & 0xff00) | (y << 8 & 0xff0000) | ((y << 24) & 0xff000000); break;
    case ADDSP: r[d] = r[13] + I.imm; break;
    case ADDSPI: r[13] += I.imm; break;
    case SUBSPI: r[13] -= I.imm; break;
    case BC: if (cond(I.c)) { nx = I.t; tb = true; } break; //f, tb only when it jumps
    case B: nx = I.t; tb = true; break; //f, taken branch for cycle count
    case BL: r[14] = (r[15] + 4) | 1; nx = I.t; tb = true; break; //f, taken branch for cycle count
    case NOP: break;
    default: return false;
    }
    return true;
}