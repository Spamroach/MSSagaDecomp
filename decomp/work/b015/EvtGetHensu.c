#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EvtHaichiInfo { s32 index; u8 bits; u8 shift; u8 kakucho; u8 pad7; } EvtHaichiInfo;
extern void GetHaichiInfo(EvtHaichiInfo *info, u16 id);
extern s32 *evtHensu;
/* code */
/* Reads event variable id: extracts its bit field and applies its extension type (sign extend, -1/-2 sentinels). */
s32 EvtGetHensu(s32 id)
{
    EvtHaichiInfo info;
    s32 value;
    s32 mask;
    s32 allBits = -1;
    s8 kakucho;

    GetHaichiInfo(&info, id);
    value = evtHensu[info.index];
    value >>= info.shift;
    if (info.bits == 1) {
        return value & 1;
    }
    if (info.bits < 32) {
        value &= (1 << info.bits) - 1;
    }
    mask = (1 << info.bits) - 1;
    value &= mask;
    kakucho = info.kakucho;
    if (kakucho == 0) {
        if ((value >> (info.bits - 1)) & 1) {
            value |= allBits << info.bits;
        }
    } else if (kakucho == 1) {
        /* raw unsigned field */
    } else if (kakucho == 2) {
        if (mask == value) {
            value = allBits;
        }
    } else if (kakucho == 3) {
        if (mask == value) {
            value = -1;
        } else if (mask - 1 == value) {
            value = -2;
        }
    }
    return value;
}
