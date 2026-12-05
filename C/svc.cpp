#include "../iss.h"

int pb[4], np;

int gc()
{
    return np ? pb[--np] : cin.get();
}

void ug(int c)
{
    if (c != EOF) pb[np++] = c;
}

u32 getint()
{
    int c = gc(), sg = 0;
    u32 v = 0;
    while (c == ' ' || (c >= 9 && c <= 13)) c = gc();
    if (c == '-' || c == '+') { sg = c; c = gc(); }
    if (c < '0' || c > '9') {
        ug(c);
        if (sg) ug(sg);
        return 0;
    }
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    ug(c);
    return sg == '-' ? -v : v;
}

void svc(int n)
{
    string s;
    int c;

    switch (n) {
    case 0x00: ex = true; break;
    case 0x10: cout.put(r[0] & 255); break;
    case 0x11:
        for (u32 a = r[0]; (c = rd(a, 1)); a++) s += (char)c;
        cout << s;
        break;
    case 0x12: cout << (int)r[0]; break;
    case 0x13:
        s = hx(r[0], 8);
        for (char &ch : s) if (ch >= 'a') ch -= 32;
        cout << "0x" << s;
        break;
    case 0x14: c = gc(); r[0] = c == EOF ? 0xffffffff : c; break;
    case 0x15: r[0] = getint(); break;
    case 0x22:
        if (r[0] != 0) { r[0] = -9; break; }
        while ((int)s.size() < (int)min(r[2], 1u << 21) && (c = gc()) != EOF) s += (char)c;
        for (int i = 0; i < (int)s.size(); i++)
            if (r[1] + i - RAMB >= RAMSZ) fault("BUS");
        for (int i = 0; i < (int)s.size(); i++) mp(r[1] + i)[0] = s[i];
        r[0] = s.size();
        break;
    case 0x23:
        if (r[0] != 1 && r[0] != 2) { r[0] = -9; break; }
        for (u32 i = 0; i < r[2]; i++) s += (char)rd(r[1] + i, 1);
        if (r[0] == 1) cout << s;
        else { cout.flush(); cerr << s; }
        r[0] = s.size();
        break;
    case 0x30: r[0] = cnt + 1; r[1] = (cnt + 1) >> 32; break;
    case 0x31: r[0] = cyc + 1; r[1] = (cyc + 1) >> 32; break;
    case 0x32:
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        r[0] = seed;
        break;
    case 0x40:
        for (int i = 0; i < 15; i++) s += rn[i] + "=" + hx(r[i], 8) + " ";
        cout.flush();
        cerr << s << "pc=" << hx(r[15], 8) << " NZCV=" << N << Z << C << V << "\n";
        break;
    case 0x41:
        for (u32 i = 0; i < r[1]; i++) {
            if (i % 16 == 0) s += (i ? "\n" : "") + hx(r[0] + i, 8) + ":";
            s += " " + hx(rd(r[0] + i, 1), 2);
        }
        if (r[1]) s += "\n";
        cout.flush();
        cerr << s;
        break;
    case 0x42: ton = true; break;
    case 0x43: ton = false; break;
    default: fault("UNDEFINED");
    }
}

