import os, re, subprocess, sys

ARM = os.environ.get("ARM", "arm-none-eabi-")
RV = os.environ.get("RV", "riscv-none-elf-")
RARS = os.environ.get("RARS", "rars.jar")
ISS = os.environ.get("ISS", "../iss")
BUILD = os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + "/../csce2303-m0-iss-student-v1.1/tools/build_dump.py"
BUILD = os.environ.get("BUILD", BUILD)
CF = ["-O2", "-ffreestanding", "-fno-builtin"]
TF = ["-mcpu=cortex-m0", "-mthumb"]
RF = ["-march=rv32i", "-mabi=ilp32"]
here = os.path.dirname(os.path.abspath(__file__))
out = os.path.join(here, "build")
os.makedirs(out, exist_ok=True)

def sh(c, inp=None):
    p = subprocess.run(c, capture_output=True, text=True, input=inp)
    if p.returncode not in (0, 255) and "rars" not in " ".join(c):
        print(" ".join(c), p.stdout, p.stderr)
    return p.stdout + p.stderr

words = [17, -4, 2303, 88, -150, 6, 731, 0, -29, 412, 55, -1000, 3, 96, 260, -8, 14, 1203, -77, 39]
q = [0xFFFFFF00, 0x00000003, 0xA5A50000, 0x00010000, 0x80000001, 0x7FFFFFFE,
     0x0000F00D, 0x00000000, 0xFFFF0000, 0xFFFFFFFF, 0x2303ACED, 0x00000AAC,
     0x9C400000, 0x00000007, 0xC3500001, 0x01000000, 0x7FFFFFFF, 0x00002303,
     0x00000101, 0x00000000, 0xEEEEEEEE, 0x00000011, 0x80000000, 0x40000000,
     0x12AB34CD, 0x00000002, 0xFFFFFFF7, 0x00000000, 0x6E000000, 0x00000020,
     0xB0B0B0B0, 0x0000000B]
text = "ali, aly & sandra - csce2303 m0 iss, fall 2026"

progs = {
    "strlen": ("strl", "ldr r0, =str", "la a0, str"),
    "bsort": ("bsort", "ldr r0, =arr\nmovs r1, #20", "la a0, arr\nli a1, 20"),
    "fib": ("fib", "movs r0, #15", "li a0, 15"),
    "sum64": ("sum64", "ldr r0, =arr64\nmovs r1, #16", "la a0, arr64\nli a1, 16"),
}

def tdata():
    s = '.section .rodata\nstr: .asciz "%s"\n.align 2\narr64: .word %s\n' % (text, ", ".join(hex(x) for x in q))
    s += ".data\narr: .word %s\n" % ", ".join(str(x) for x in words)
    return s

def rdata():
    s = '.data\nstr: .asciz "%s"\n.align 2\narr64: .word %s\n' % (text, ", ".join(hex(x) for x in q))
    s += "arr: .word %s\n" % ", ".join(str(x) for x in words)
    return s

def tharness(p, fn, body):
    name, setup, _ = progs[p]
    pr = "mov r0, r10\nsvc #0x12\n"
    if p == "sum64": pr = "mov r0, r11\nsvc #0x13\nmov r0, r10\nsvc #0x13\n"
    if p == "bsort": pr = "ldr r6, =arr\nmovs r7, #20\nps:\nldr r0, [r6]\nsvc #0x12\nmovs r0, #32\nsvc #0x10\nadds r6, #4\nsubs r7, #1\nbne ps\n"
    return f"""@ main(void) is not used: entry is _start.
.syntax unified
.cpu cortex-m0
.thumb
.section .vectors, "a"
.word 0x20040000
.word _start
.text
.thumb_func
.global _start
_start:
svc #0x30
mov r8, r0
svc #0x31
mov r9, r0
{setup}
bl {fn}
mov r10, r0
mov r11, r1
svc #0x31
mov r4, r0
svc #0x30
mov r5, r0
mov r1, r9
subs r0, r4, r1
svc #0x12
movs r0, #32
svc #0x10
mov r1, r8
subs r0, r5, r1
svc #0x12
movs r0, #10
svc #0x10
{pr}movs r0, #0
svc #0x00
.ltorg
.thumb_func
null:
bx lr
{body}
{tdata()}"""

def rharness(p, fn, body):
    name, _, setup = progs[p]
    pr = "mv a0, s2\nli a7, 1\necall\n"
    if p == "sum64": pr = "mv a0, s3\nli a7, 34\necall\nmv a0, s2\nli a7, 34\necall\n"
    if p == "bsort": pr = "la s4, arr\nli s5, 20\nps:\nlw a0, 0(s4)\nli a7, 1\necall\nli a0, 32\nli a7, 11\necall\naddi s4, s4, 4\naddi s5, s5, -1\nbnez s5, ps\n"
    return f"""{rdata()}
.text
main:
csrr s10, instret
{setup}
jal {fn}
mv s2, a0
mv s3, a1
csrr s11, instret
sub a0, s11, s10
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
{pr}li a7, 10
ecall
null:
ret
{body}
"""

def rars_clean(s):
    keep = []
    for l in s.splitlines():
        t = l.strip()
        if re.match(r"\.(file|option|attribute|ident|size|type|section|p2align|align|globl)\b", t): continue
        keep.append(l)
    s = "\n".join(keep)
    return re.sub(r"\.L(\w+)", r"L_\1", s)

def thumb_body(p, impl):
    if impl == "hand": return open(f"{here}/{p}/thumb.s").read()
    s = sh([ARM + "gcc"] + TF + CF + ["-S", "-o", "-", f"{here}/{p}/func.c"])
    s = "\n".join(l for l in s.splitlines() if not re.match(r"\s*\.(cpu|arch|eabi_attribute|file|ident|syntax|fpu)\b", l))
    return ".thumb\n" + s + "\n.thumb\n"

def rv_body(p, impl):
    if impl == "hand": return open(f"{here}/{p}/rv32i.s").read()
    return rars_clean(sh([RV + "gcc"] + RF + CF + ["-S", "-o", "-", f"{here}/{p}/func.c"]))

def tsize(p, impl):
    o = f"{out}/{p}_{impl}_t.o"
    if impl == "hand":
        src = f"{out}/{p}_hand_t.s"
        open(src, "w").write(".syntax unified\n.cpu cortex-m0\n.thumb\n.text\n" + thumb_body(p, impl))
        sh([ARM + "gcc"] + TF + ["-c", "-x", "assembler", src, "-o", o])
    else:
        sh([ARM + "gcc"] + TF + CF + ["-c", f"{here}/{p}/func.c", "-o", o])
    return osize(ARM, o)

def rsize(p, impl):
    o = f"{out}/{p}_{impl}_r.o"
    if impl == "hand":
        src = f"{out}/{p}_hand_r.s"
        open(src, "w").write(".text\n" + rv_body(p, impl))
        sh([RV + "gcc"] + RF + ["-c", "-x", "assembler", src, "-o", o])
    else:
        sh([RV + "gcc"] + RF + CF + ["-c", f"{here}/{p}/func.c", "-o", o])
    return osize(RV, o)

def osize(pre, o):
    for l in sh([pre + "readelf", "-SW", o]).splitlines():
        m = re.search(r"\]\s+\.text\s+\S+\s+\S+\s+\S+\s+([0-9a-f]+)", l)
        if m: return int(m.group(1), 16)

def trun(p, fn, body, cpu, tag):
    s = f"{out}/{p}_{tag}.s"
    open(s, "w").write(tharness(p, fn, body))
    sh(["python3", BUILD, s, "--toolchain", os.path.dirname(sh(["which", ARM + "gcc"]).strip())])
    o = sh([ISS, "--cpu", cpu, s[:-2] + ".dump"])
    l = o.split("\n")
    c, i = l[0].split()
    return int(c), int(i), l[1].strip()

def rrun(p, fn, body, tag):
    s = f"{out}/{p}_{tag}_rars.s"
    open(s, "w").write(rharness(p, fn, body))
    o = subprocess.run(["java", "-jar", RARS, "nc", "me", s], capture_output=True, text=True).stdout
    l = [x for x in o.splitlines() if x.strip()]
    return int(l[0]), l[1].strip()

rows = []
for p in progs:
    name = progs[p][0]
    nb = {}
    for cpu in ("m0", "m0plus"):
        nb[cpu] = trun(p, "null", "", cpu, "null")
    rn = rrun(p, "null", "", "null")[0]
    for impl in ("hand", "c"):
        r = {"prog": p, "impl": impl}
        tb = thumb_body(p, impl)
        for cpu in ("m0", "m0plus"):
            c, i, res = trun(p, name, tb, cpu, impl)
            pen = 3 if cpu == "m0" else 2
            r["ti"] = i - (nb[cpu][1] - 1)
            r["c_" + cpu] = c - (nb[cpu][0] - pen)
            r["tres"] = res
        ri, rres = rrun(p, name, rv_body(p, impl), impl)
        r["ri"] = ri - (rn - 1)
        r["rres"] = rres
        r["ts"] = tsize(p, impl)
        r["rs"] = rsize(p, impl)
        r["ov"] = (nb["m0"][1] - 1, nb["m0"][0] - 3, nb["m0plus"][0] - 2, rn - 1)
        rows.append(r)

print("overhead subtracted per program (Thumb instr, M0 cycles, M0+ cycles, RV32I instr):")
for r in rows[::2]:
    print(f"  {r['prog']}: {r['ov']}")
print()
print("| program | version | Thumb .text (B) | RV32I .text (B) | Thumb instr | RV32I instr | M0 cycles | M0 CPI | M0+ cycles | M0+ CPI |")
print("|---|---|---|---|---|---|---|---|---|---|")
for r in rows:
    print(f"| {r['prog']} | {r['impl']} | {r['ts']} | {r['rs']} | {r['ti']} | {r['ri']} | {r['c_m0']} | {r['c_m0']/r['ti']:.2f} | {r['c_m0plus']} | {r['c_m0plus']/r['ti']:.2f} |")
print()
for r in rows:
    print(f"{r['prog']:6} {r['impl']:4} thumb result: {r['tres']} | rv32i result: {r['rres']}")
