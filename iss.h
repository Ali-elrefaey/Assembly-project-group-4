#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <cstdint>
#include <cstdlib>
using namespace std;

typedef uint32_t u32;

const u32 ROMSZ = 1 << 20;
const u32 RAMB = 0x20000000;
const u32 RAMSZ = 256 << 10;

enum {
    UND, LSLI, LSRI, ASRI, ADDR, SUBR, ADD3, SUB3, MOVI, CMPI, ADD8, SUB8,
    AND, EOR, LSL, LSR, ASR, ADC, SBC, ROR, TST, RSB, CMP, CMN, ORR, MUL, BIC, MVN,
    ADDH, CMPH, MOVH, BX, BLX, LDRL,
    STR, STRH, STRB, LDRSB, LDR, LDRH, LDRB, LDRSH,
    STRI, LDRI, STRBI, LDRBI, STRHI, LDRHI, STRSP, LDRSP,
    ADR, ADDSP, ADDSPI, SUBSPI, SXTH, SXTB, UXTH, UXTB, REV,
    PUSH, POP, NOP, STM, LDM, BC, B, BL, SVC
    };

struct Ins { int op, d, n, m, c, l; u32 imm, t; };

extern Ins I;
extern string rn[];
extern u32 r[16], nx, ts, te;
extern int N, Z, C, V;
extern u32 wa[16], wv[16];
extern int wn[16], nw;
extern bool ex, tb, ton;
extern uint64_t cnt, cyc;
extern u32 seed;
extern int acc;

// A
void dec(u32 pc, u32 h, u32 h2);
string dis(u32 pc, u32 h, u32 h2);
void disasm();
bool ldst();

// B
bool alu();

// C
string hx(u32 v, int w = 0);
void quit(int c);
void fault(string s);
uint8_t *mp(u32 a);
u32 rd(u32 a, int n);
void wr(u32 a, u32 v, int n);
void load(string f);
void reset();
void svc(int n);
