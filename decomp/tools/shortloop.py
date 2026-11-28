"""Make Ps2EeAs pad R5900 short loops the way the original assembler did.

The R5900 has an erratum with very short loops, so the assemblers pad them with nops. The assembler that
built the game padded a backward branch to at least 4 instructions after its target (6 with the branch
and its delay slot); Ps2EeAs 1.9.25 pads to one more. No C input changes that, so compile_unit() in
check.py runs gcc's .s output through fix() before assembling:

    $L6:  sb $0,0($4) / addiu $5,$5,-1 / bgez $5,$L6 / delay
becomes
    $L6:  sb $0,0($4) / addiu $5,$5,-1 / (nops up to 4 instructions after $L6) / .word <bgez $5,$L6> / delay

The padding and the branch offset are assembler expressions, so instructions Ps2EeAs inserts itself
(hazard nops) are counted correctly. Ps2EeAs does not see a .word as a branch, so it adds nothing.
"""
import re

PAD_TO = 16            # bytes from the loop label to the branch
MAX_BODY = 8           # loops with more instruction lines than this are never short
REGS = {'zero': 0, 'at': 1, 'v0': 2, 'v1': 3, 'a0': 4, 'a1': 5, 'a2': 6, 'a3': 7,
        't0': 8, 't1': 9, 't2': 10, 't3': 11, 't4': 12, 't5': 13, 't6': 14, 't7': 15,
        's0': 16, 's1': 17, 's2': 18, 's3': 19, 's4': 20, 's5': 21, 's6': 22, 's7': 23,
        't8': 24, 't9': 25, 'k0': 26, 'k1': 27, 'gp': 28, 'sp': 29, 'fp': 30, 's8': 30, 'ra': 31}
TWO_REG = {'beq': 4, 'bne': 5, 'beql': 20, 'bnel': 21}
ONE_REG = {'blez': (6 << 26), 'bgtz': (7 << 26), 'blezl': (22 << 26), 'bgtzl': (23 << 26),
           'bltz': (1 << 26) | (0 << 16), 'bgez': (1 << 26) | (1 << 16),
           'bltzl': (1 << 26) | (2 << 16), 'bgezl': (1 << 26) | (3 << 16)}
ZERO_CMP = {'beqz': 'beq', 'bnez': 'bne', 'beqzl': 'beql', 'bnezl': 'bnel'}
FPU = {'bc1f': 0x45000000, 'bc1t': 0x45010000, 'bc1fl': 0x45020000, 'bc1tl': 0x45030000}
LABEL = re.compile(r'^(\$?[\w.]+):\s*(#.*)?$')
INSN = re.compile(r'^\s+([a-z][\w.]*)\s*(.*?)\s*(#.*)?$')


def reg(tok):
    tok = tok.strip()
    if not tok.startswith('$'):
        return None
    name = tok[1:]
    if name.isdigit():
        return int(name)
    return REGS.get(name)


def encode(op, args):
    """Branch opcode with a zero offset, or None when this is not a plain register branch."""
    parts = [a.strip() for a in args.split(',')]
    if op in ZERO_CMP and len(parts) == 2:
        op, parts = ZERO_CMP[op], [parts[0], '$0', parts[1]]
    if op in TWO_REG and len(parts) == 3:
        rs, rt = reg(parts[0]), reg(parts[1])
        if rs is None or rt is None:
            return None
        return (TWO_REG[op] << 26) | (rs << 21) | (rt << 16), parts[2]
    if op in ONE_REG and len(parts) == 2:
        rs = reg(parts[0])
        return None if rs is None else (ONE_REG[op] | (rs << 21), parts[1])
    if op in FPU and len(parts) == 1:
        return FPU[op], parts[0]
    if op == 'b' and len(parts) == 1:
        return 4 << 26, parts[0]
    return None


def is_insn(line):
    m = INSN.match(line)
    return bool(m) and not m.group(1).startswith('.')


def fix(text):
    lines = text.split('\n')
    out = []
    labels = {}             # label -> index in out
    noreorder = False
    for line in lines:
        s = line.strip()
        if s.startswith('.set'):
            if s.split()[1:2] == ['noreorder']:
                noreorder = True
            elif s.split()[1:2] == ['reorder']:
                noreorder = False
        m = LABEL.match(s)
        if m:
            labels[m.group(1)] = len(out)
            out.append(line)
            continue
        m = INSN.match(line)
        if m and not m.group(1).startswith('.'):
            enc = encode(m.group(1), m.group(2))
            if enc:
                word, target = enc
                if target in labels:
                    body = [l for l in out[labels[target] + 1:] if is_insn(l)]
                    if len(body) <= MAX_BODY:
                        # Encoding the branch as data also hides the COP1 condition hazard.
                        if m.group(1) in FPU and body and body[-1].lstrip().startswith('c.'):
                            out.append('\tnop')
                        out += [f'\t.if (. - {target}) < {PAD_TO}  # short loop: pad like the original assembler',
                                f'\t.space {PAD_TO} - (. - {target})',
                                '\t.endif',
                                f'\t.word 0x{word:08X} | ((({target} - . - 4) >> 2) & 0xFFFF)  # {m.group(1)} {m.group(2)}']
                        if not noreorder:
                            out.append('\tnop')
                        continue
        out.append(line)
    return '\n'.join(out)
