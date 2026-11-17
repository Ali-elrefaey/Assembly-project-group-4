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
    default: fault("UNDEFINED");
    }
}

