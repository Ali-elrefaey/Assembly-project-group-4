#include "../iss.h"

u32 r[16], old[16], nx;
int N, Z, C, V;

uint64_t cnt, cyc, lim = 100000000;
u32 seed = 2463534242u;
bool cpu, ex, tr, tb, ton = true;
int acc;
ofstream tf;

void quit(int c)
{
    cout.flush();
    if (tr) tf.flush();
    exit(c);
}

void tline(u32 pc, u32 h, u32 h2, bool w)
{
    string s = hx(pc, 8) + " " + hx(h, 4) + (w ? hx(h2, 4) : "");
    for (int i = 0; i < 15; i++)
        if (r[i] != old[i]) s += " " + rn[i] + "=" + hx(r[i], 8);
    for (int i = 1; i < nw; i++)
        for (int j = i; j > 0 && wa[j] < wa[j - 1]; j--) {
            swap(wa[j], wa[j - 1]);
            swap(wv[j], wv[j - 1]);
            swap(wn[j], wn[j - 1]);
        }
    for (int i = 0; i < nw; i++) s += " [" + hx(wa[i], 8) + "]=" + hx(wv[i], wn[i] * 2);
    s += " NZCV=" + to_string(N) + to_string(Z) + to_string(C) + to_string(V);
    tf << s << " ; " << dis(pc, h, h2) << "\n";
}

void step()
{
    u32 pc = r[15], h = rd(pc, 2), h2 = 0;
    bool w = h >> 11 >= 0x1d;
    if (w) h2 = rd(pc + 2, 2);
    acc = 0;
    tb = false;
    dec(pc, h, h2);
    if (tr) copy(r, r + 16, old);
    nw = 0;
    nx = pc + (w ? 4 : 2);

    if (I.op == SVC) { svc(I.imm); nw = 0; acc = 0; }
    else if (!alu() && !ldst()) fault("UNDEFINED");

    r[15] = nx;
    cnt++;
    cyc += 1 + acc + (tb ? (cpu ? 1 : 2) : 0) + (w ? 1 : 0);
    if (tr && ton) tline(pc, h, h2, w);
    if (ex) quit(r[0] & 255);
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    string f, t;
    bool ds = false;

    for (int i = 1; i < argc; i++) {
        string a = argv[i];
        if (a == "--disasm") ds = true;
        else if (a == "--trace" && i + 1 < argc) t = argv[++i];
        else if (a == "--max-instr" && i + 1 < argc) lim = stoull(argv[++i]);
        else if (a == "--seed" && i + 1 < argc) seed = stoul(argv[++i]);
        else if (a == "--cpu" && i + 1 < argc) cpu = string(argv[++i]) == "m0plus";
        else f = a;
    }
    if (f.empty()) {
        cerr << "usage: iss [--disasm] [--trace FILE] [--max-instr N] [--seed N] [--cpu m0|m0plus] PROGRAM\n";
        return 253;
    }

    load(f);
    if (ds) { disasm(); return 0; }
    if (!t.empty()) {
        tf.open(t);
        if (!tf) { cerr << "cannot open " << t << "\n"; return 253; }
        tr = true;
    }

    reset();
    while (true) {
        if (cnt >= lim) {
            cout.flush();
            cerr << "LIMIT at pc=0x" << hx(r[15], 8) << "\n";
            quit(254);
        }
        step();
    }
}
