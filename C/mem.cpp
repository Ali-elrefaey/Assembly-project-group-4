#include "../iss.h"

uint8_t rom[ROMSZ], ram[RAMSZ];
u32 wa[16], wv[16], ts, te;
int wn[16], nw;

string hx(u32 v, int w)
{
    stringstream s;
    s << hex << setw(w) << setfill('0') << v;
    return s.str();
}

void fault(string s)
{
    cout.flush();
    cerr << "FAULT " << s << " at pc=0x" << hx(r[15], 8) << "\n";
    quit(255);
}

uint8_t *mp(u32 a)
{
    if (a < ROMSZ) return rom + a;
    if (a - RAMB < RAMSZ) return ram + (a - RAMB);
    return nullptr;
}

u32 rd(u32 a, int n)
{
    if (a % n) fault("UNALIGNED");
    uint8_t *p = mp(a);
    if (!p) fault("BUS");
    acc++;
    u32 v = 0;
    for (int i = n - 1; i >= 0; i--) v = v << 8 | p[i];
    return v;
}

void wr(u32 a, u32 v, int n)
{
    if (a % n) fault("UNALIGNED");
    if (a - RAMB >= RAMSZ) fault("BUS");
    if (n < 4) v &= (1u << 8 * n) - 1;
    acc++;
    for (int i = 0; i < n; i++) ram[a - RAMB + i] = v >> 8 * i;
    wa[nw] = a; wv[nw] = v; wn[nw++] = n;
}

void lerr(string s)
{
    cerr << "load error: " << s << "\n";
    exit(253);
}

void load(string f)
{
    ifstream in(f, ios::binary);
    if (!in) lerr("cannot open " + f);
    int n = 0;

    if (f.size() > 4 && f.substr(f.size() - 4) == ".bin") {
        in.read((char *)rom, ROMSZ);
        if (!in.gcount()) lerr("empty file");
        return;
    }

    string ln, sec;
    while (getline(in, ln)) {
        size_t p = ln.find("Hex dump of section '");
        if (p != string::npos) {
            sec = ln.substr(p + 21);
            sec = sec.substr(0, sec.find('\''));
            continue;
        }
        p = ln.find_first_not_of(" \t");
        if (p == string::npos || ln.compare(p, 2, "0x")) continue;
        string s = ln.substr(p), h;
        u32 a = stoul(s.substr(2, 8), nullptr, 16);
        for (int i = 11; i < 46 && i < (int)s.size(); i++)
            if (s[i] != ' ' && s[i] != '\r') h += s[i];
        if (h.size() % 2 || h.find_first_not_of("0123456789abcdefABCDEF") != string::npos) lerr("bad data line");
        for (int i = 0; i < (int)h.size(); i += 2) {
            uint8_t *q = mp(a);
            if (!q) lerr("byte outside ROM and RAM");
            *q = stoi(h.substr(i, 2), nullptr, 16);
            if (sec == ".text") {
                if (!te) ts = a;
                te = a + 1;
            }
            a++; n++;
        }
    }
    if (!n) lerr("no data lines");
}

void reset()
{
    r[13] = rd(0, 4) & ~3u;
    r[15] = rd(4, 4);
    r[14] = 0xffffffff;
    if (!(r[15] & 1)) fault("INVSTATE");
    r[15] &= ~1u;
}

