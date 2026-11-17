#include "../iss.h"

Ins I;

string rn[] = {"r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r8", "r9", "r10", "r11", "r12", "sp", "lr", "pc"};
string dn[] = {"r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r8", "r9", "sl", "fp", "ip", "sp", "lr", "pc"};

string nm[] = {"?", "lsls", "lsrs", "asrs", "adds", "subs", "adds", "subs", "movs", "cmp", "adds", "subs",
"ands", "eors", "lsls", "lsrs", "asrs", "adcs", "sbcs", "rors", "tst", "negs", "cmp", "cmn", "orrs", "muls", "bics", "mvns",
"add", "cmp", "mov", "bx", "blx", "ldr",
"str", "strh", "strb", "ldrsb", "ldr", "ldrh", "ldrb", "ldrsh",
"str", "ldr", "strb", "ldrb", "strh", "ldrh", "str", "ldr",
"add", "add", "add", "sub", "sxth", "sxtb", "uxth", "uxtb", "rev",
"push", "pop", "nop", "stmia", "ldmia", "b", "b", "bl", "svc"};

string cc[] = {"eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le"};

int sx(u32 v, int b)
{
    return (int)(v << (32 - b)) >> (32 - b);
}

void dec(u32 pc, u32 h, u32 h2)
{
    I = {};
    int lo = h & 7, mid = h >> 3 & 7, hi = h >> 6 & 7, top = h >> 8 & 7;

    if (h >> 11 >= 0x1d) {
        if ((h & 0xf800) != 0xf000 || (h2 & 0xd000) != 0xd000) return;
        u32 s = h >> 10 & 1, j1 = h2 >> 13 & 1, j2 = h2 >> 11 & 1;
        u32 o = s << 24 | !(j1 ^ s) << 23 | !(j2 ^ s) << 22 | (h & 0x3ff) << 12 | (h2 & 0x7ff) << 1;
        I.op = BL;
        I.t = pc + 4 + sx(o, 25);
    }
    else if (h >> 11 < 3) {
        I.op = LSLI + (h >> 11);
        I.d = lo; I.m = mid; I.imm = h >> 6 & 31;
        if (I.op != LSLI && !I.imm) I.imm = 32;
    }
    else if (h >> 11 == 3) {
        I.op = ADDR + (h >> 9 & 3);
        I.d = lo; I.n = mid; I.m = hi; I.imm = hi;
    }
    else if (h >> 13 == 1) {
        I.op = MOVI + (h >> 11 & 3);
        I.d = I.n = top; I.imm = h & 255;
    }
    else if (h >> 10 == 0x10) {
        I.op = AND + (h >> 6 & 15);
        I.d = I.n = lo; I.m = mid;
    }
    else if (h >> 10 == 0x11) {
        int o = h >> 8 & 3;
        I.d = I.n = (h >> 4 & 8) | lo; I.m = h >> 3 & 15;
        if (o < 3) I.op = ADDH + o;
        else if (!(h & 7)) I.op = h & 0x80 ? BLX : BX;
    }
    else if (h >> 11 == 9) {
        I.op = LDRL;
        I.d = top; I.imm = (h & 255) * 4; I.t = ((pc + 4) & ~3u) + I.imm;
    }
    else if (h >> 12 == 5) {
        I.op = STR + (h >> 9 & 7);
        I.d = lo; I.n = mid; I.m = hi;
    }
    else if (h >> 13 == 3) {
        I.op = STRI + (h >> 11 & 3);
        I.d = lo; I.n = mid; I.imm = (h >> 6 & 31) << (h & 0x1000 ? 0 : 2);
    }
    else if (h >> 12 == 8) {
        I.op = STRHI + (h >> 11 & 1);
        I.d = lo; I.n = mid; I.imm = (h >> 6 & 31) * 2;
    }
    else if (h >> 12 == 9) {
        I.op = STRSP + (h >> 11 & 1);
        I.d = top; I.n = 13; I.imm = (h & 255) * 4;
    }
    else if (h >> 11 == 0x14) {
        I.op = ADR;
        I.d = top; I.imm = (h & 255) * 4; I.t = ((pc + 4) & ~3u) + I.imm;
    }
    else if (h >> 11 == 0x15) {
        I.op = ADDSP;
        I.d = top; I.n = 13; I.imm = (h & 255) * 4;
    }
    else if ((h & 0xff00) == 0xb000) {
        I.op = h & 0x80 ? SUBSPI : ADDSPI;
        I.d = I.n = 13; I.imm = (h & 127) * 4;
    }
    else if ((h & 0xff00) == 0xb200) {
        I.op = SXTH + (h >> 6 & 3);
        I.d = lo; I.m = mid;
    }
    else if ((h & 0xffc0) == 0xba00) {
        I.op = REV;
        I.d = lo; I.m = mid;
    }
    else if ((h & 0xfe00) == 0xb400) {
        I.op = PUSH;
        I.l = (h & 255) | (h & 0x100) << 6;
    }
    else if ((h & 0xfe00) == 0xbc00) {
        I.op = POP;
        I.l = (h & 255) | (h & 0x100) << 7;
    }
    else if (h == 0xbf00) I.op = NOP;
    else if (h >> 12 == 0xc) {
        I.op = h & 0x800 ? LDM : STM;
        I.n = top; I.l = h & 255;
    }
    else if (h >> 12 == 0xd) {
        I.c = h >> 8 & 15;
        if (I.c == 15) { I.op = SVC; I.imm = h & 255; }
        else if (I.c < 14) { I.op = BC; I.t = pc + 4 + sx(h & 255, 8) * 2; }
    }
    else if (h >> 11 == 0x1c) {
        I.op = B;
        I.t = pc + 4 + sx(h & 0x7ff, 11) * 2;
    }
}

string rl(int l)
{
    string s = "{";
    for (int i = 0; i < 16; i++) {
        if (!(l >> i & 1)) continue;
        if (s.size() > 1) s += ", ";
        s += dn[i];
    }
    return s + "}";
}

string und(u32 h)
{
    if ((h & 0xff00) == 0xbe00) return "bkpt 0x" + hx(h & 255, 4);
    if ((h & 0xff00) == 0xde00) return "udf #" + to_string(h & 255);
    if ((h & 0xffc0) == 0xba40) return "rev16 " + dn[h & 7] + ", " + dn[h >> 3 & 7];
    if ((h & 0xffc0) == 0xbac0) return "revsh " + dn[h & 7] + ", " + dn[h >> 3 & 7];
    if (h == 0xb662) return "cpsie i";
    if (h == 0xb672) return "cpsid i";
    if (h == 0xbf10) return "yield";
    if (h == 0xbf20) return "wfe";
    if (h == 0xbf30) return "wfi";
    if (h == 0xbf40) return "sev";
    return "@ <UNDEFINED> instruction: 0x" + hx(h, 4);
}

string dis(u32 pc, u32 h, u32 h2)
{
    dec(pc, h, h2);
    int op = I.op;
    string o = nm[op], d = dn[I.d], n = dn[I.n], m = dn[I.m], k = "#" + to_string(I.imm);

    if (op == UND) return und(h);
    if (op == LSLI && !I.imm) return "movs " + d + ", " + m;
    if (op <= ASRI) return o + " " + d + ", " + m + ", " + k;
    if (op <= SUBR) return o + " " + d + ", " + n + ", " + m;
    if (op <= SUB3) return o + " " + d + ", " + n + ", " + k;
    if (op <= SUB8) return o + " " + d + ", " + k;
    if (op <= MVN) return o + " " + d + ", " + m;
    if (op == MOVH && h == 0x46c0) return "nop";
    if (op <= MOVH) return o + " " + d + ", " + m;
    if (op <= BLX) return o + " " + m;
    if (op == LDRL) return "ldr " + d + ", [pc, " + k + "]";
    if (op <= LDRSH) return o + " " + d + ", [" + n + ", " + m + "]";
    if (op <= LDRSP) return o + " " + d + ", [" + n + ", " + k + "]";
    if (op == ADR) return "add " + d + ", pc, " + k;
    if (op == ADDSP) return "add " + d + ", sp, " + k;
    if (op <= SUBSPI) return o + " sp, " + k;
    if (op <= REV) return o + " " + d + ", " + m;
    if (op == NOP) return "nop";
    if (op <= POP) return o + " " + rl(I.l);
    if (op == STM) return "stmia " + n + "!, " + rl(I.l);
    if (op == LDM) return "ldmia " + n + (I.l >> I.n & 1 ? "" : "!") + ", " + rl(I.l);
    if (op == BC) return "b" + cc[I.c] + " " + hx(I.t);
    if (op <= BL) return o + " " + hx(I.t);
    return "svc " + to_string(I.imm);
}

u32 pk(u32 a)
{
    uint8_t *p = mp(a), *q = mp(a + 1);
    return p && q ? *p | *q << 8 : 0;
}

void disasm()
{
    for (u32 a = ts; a + 1 < te; ) {
        u32 h = pk(a), h2 = pk(a + 2);
        bool w = h >> 11 >= 0x1d;
        string s = dis(a, h, h2);
        if (w) cout << hx(a, 8) << ": " << hx(h, 4) << hx(h2, 4) << "  " << s << "\n";
        else cout << hx(a, 8) << ": " << hx(h, 4) << "      " << s << "\n";
        a += w ? 4 : 2;
    }
}
