#include "common.h"
#include "game_decls.h"
/* decls */
typedef void (*EvtCommandFunc)(s32 cmd, s32 *args, s32 count);
typedef u8 *(*EvtExVarFunc)(s32 var, s32 index);
/* unprototyped view of DaishoHikaku: the original passes ExpValue's 64-bit results without truncating them */
typedef s32 (*EvtCompareFunc)();
/* SetValue as this caller sees it: the id is passed as a full word (SetValue itself takes a u16) */
typedef void (*EvtSetValueFunc)(s32 id, long value);
extern char D_003B35F0[];
extern void EvtSetHairetsu(u16 id, s32 index, s32 value);
extern int printf(const char *fmt, ...);
extern void *memcpy(void *dst, const void *src, unsigned int size);
/* code */
/* Event script interpreter: runs commands from the event program counter until a wait or end command. */
s32 EvtMain(void)
{
    EvtOperand dst;
    EvtOperand src1;
    EvtOperand src2;
    EvtOperand src3;
    s32 args[8];
    s32 op;
    s32 tmp;
    s32 value;
    s32 kakucho;
    s32 count;
    u8 *ptr;
    s32 flag;
    long expA;
    long expB;

    for (;;) {
        if (evtWaitFlag != 0) {
            return 0;
        }
        D_003CAB90 += GetValue(D_003CAB90, &op, &tmp);
        switch (op) {
        case 0x00:
            evtWaitFlag++;
            return 0;
        case 0x01:
        case 0x02:
            D_003CAB90 = D_003CAB90 + GetValue(D_003CAB90, &value, &tmp) + value;
            break;
        case 0x03:
        case 0x04:
            if (flag == 1) {
                flag = 0;
                D_003CAB90 = D_003CAB90 + GetValue(D_003CAB90, &value, &tmp) + value;
            } else {
                value = GetValue(D_003CAB90, &value, &tmp);
                D_003CAB90 += value;
            }
            break;
        case 0x0A:
        case 0x0B:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            if (dst.idType == 2) {
                tmp = 0;
            } else {
                tmp = GetKakucho(dst.id);
            }
            kakucho = 0;
            if (src1.idType != 2) {
                kakucho = GetKakucho(src1.id);
            }
            expA = ExpValue(dst.value, tmp);
            expB = ExpValue(src1.value, kakucho);
            value = ((EvtCompareFunc)DaishoHikaku)(expA, tmp, expB, kakucho);
            flag = value == 0;
            break;
        case 0x0C:
        case 0x0D:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            if (dst.idType == 2) {
                tmp = 0;
            } else {
                tmp = GetKakucho(dst.id);
            }
            kakucho = 0;
            if (src1.idType != 2) {
                kakucho = GetKakucho(src1.id);
            }
            expA = ExpValue(dst.value, tmp);
            expB = ExpValue(src1.value, kakucho);
            value = ((EvtCompareFunc)DaishoHikaku)(expA, tmp, expB, kakucho);
            flag = value != 2;
            break;
        case 0x0E:
        case 0x0F:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            if (dst.idType == 2) {
                tmp = 0;
            } else {
                tmp = GetKakucho(dst.id);
            }
            kakucho = 0;
            if (src1.idType != 2) {
                kakucho = GetKakucho(src1.id);
            }
            expA = ExpValue(dst.value, tmp);
            expB = ExpValue(src1.value, kakucho);
            value = ((EvtCompareFunc)DaishoHikaku)(expA, tmp, expB, kakucho);
            flag = value == 1;
            break;
        case 0x10:
        case 0x11:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            if (dst.idType == 2) {
                tmp = 0;
            } else {
                tmp = GetKakucho(dst.id);
            }
            kakucho = 0;
            if (src1.idType != 2) {
                kakucho = GetKakucho(src1.id);
            }
            expA = ExpValue(dst.value, tmp);
            expB = ExpValue(src1.value, kakucho);
            value = ((EvtCompareFunc)DaishoHikaku)(expA, tmp, expB, kakucho);
            flag = value != 0;
            break;
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
            count = 0;
            D_003CAB90 += GetData(D_003CAB90, &dst);
            value = dst.id;
            for (; count < op - 0x1E; count++) {
                D_003CAB90 += GetData(D_003CAB90, &src1);
                args[count] = src1.value;
            }
            ((EvtCommandFunc)EvtFunc)(value, args, count);
            break;
        case 0x28:
        case 0x29:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, src1.value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, src1.value);
            }
            break;
        case 0x2A:
        case 0x2B:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            dst.value += src1.value;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, dst.value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, dst.value);
            }
            break;
        case 0x2C:
        case 0x2D:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            dst.value -= src1.value;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, dst.value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, dst.value);
            }
            break;
        case 0x2E:
        case 0x2F:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            D_003CAB90 += GetData(D_003CAB90, &src2);
            value = src1.value * src2.value;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, value);
            }
            break;
        case 0x30:
        case 0x31:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            D_003CAB90 += GetData(D_003CAB90, &src2);
            value = src1.value / src2.value;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, value);
            }
            break;
        case 0x32:
        case 0x33:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            D_003CAB90 += GetData(D_003CAB90, &src2);
            value = src1.value % src2.value;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, value);
            }
            break;
        case 0x3C:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            dst.value++;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, dst.value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, dst.value);
            }
            break;
        case 0x3D:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            dst.value--;
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, dst.value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, dst.value);
            }
            break;
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
        case 0x4A:
        case 0x4B:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            ptr = ((EvtExVarFunc)ExVarFunc)(dst.value, 0);
            if (op == 0x46 || op == 0x47) {
                memcpy(ptr, &src1.value, 1);
            } else if (op == 0x48 || op == 0x49) {
                memcpy(ptr, &src1.value, 2);
            } else {
                memcpy(ptr, &src1.value, 4);
            }
            break;
        case 0x4C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            D_003CAB90 += GetData(D_003CAB90, &src2);
            D_003CAB90 += GetData(D_003CAB90, &src3);
            ptr = ((EvtExVarFunc)ExVarFunc)(dst.value, src1.value) + src2.value;
            if (op == 0x4C || op == 0x4D) {
                memcpy(ptr, &src3.value, 1);
            } else if (op == 0x4E || op == 0x4F) {
                memcpy(ptr, &src3.value, 2);
            } else {
                memcpy(ptr, &src3.value, 4);
            }
            break;
        case 0x5A:
        case 0x5B:
        case 0x5C:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            ptr = ((EvtExVarFunc)ExVarFunc)(src1.value, 0);
            value = 0;
            if (op == 0x5A) {
                memcpy(&value, ptr, 1);
            } else if (op == 0x5B) {
                memcpy(&value, ptr, 2);
            } else {
                memcpy(&value, ptr, 4);
            }
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, value);
            }
            break;
        case 0x5E:
        case 0x5F:
        case 0x60:
            D_003CAB90 += GetData(D_003CAB90, &dst);
            D_003CAB90 += GetData(D_003CAB90, &src1);
            D_003CAB90 += GetData(D_003CAB90, &src2);
            D_003CAB90 += GetData(D_003CAB90, &src3);
            ptr = ((EvtExVarFunc)ExVarFunc)(src1.value, src2.value) + src3.value;
            value = 0;
            if (op == 0x5E) {
                memcpy(&value, ptr, 1);
            } else if (op == 0x5F) {
                memcpy(&value, ptr, 2);
            } else {
                memcpy(&value, ptr, 4);
            }
            if (dst.idType == 1) {
                EvtSetHairetsu(dst.id, dst.index, value);
            } else {
                ((EvtSetValueFunc)SetValue)(dst.id, value);
            }
            break;
        case 0x7F:
            return 1;
        default:
            printf(D_003B35F0, op);
            for (;;) {
            }
        }
    }
}
