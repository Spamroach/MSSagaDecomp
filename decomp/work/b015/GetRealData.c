#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EvtHaichiInfo { s32 index; u8 bits; u8 shift; u8 kakucho; u8 pad7; } EvtHaichiInfo;
extern void GetHaichiInfo(EvtHaichiInfo *info, u16 id);
extern s32 *evtHensu;
/* code */
/* Reads event variable id into *out, like EvtGetHensu but with its own (high-bit mask based) handling of the extension types. */
void GetRealData(s32 pos, s32 id, s32 *out)
{
    EvtHaichiInfo info;
    s32 high;
    s8 kakucho;

    GetHaichiInfo(&info, id);
    *out = evtHensu[info.index] >> info.shift;
    if (info.bits == 1) {
        *out &= 1;
        return;
    }
    if (info.bits < 32) {
        *out &= (1 << info.bits) - 1;
        high = ((1 << (32 - info.bits)) - 1) << info.bits;
        kakucho = info.kakucho;
        if (kakucho == 0) {
            if ((*out >> (info.bits - 1)) & 1) {
                *out |= high;
            }
        } else if (kakucho == 1) {
            /* raw unsigned field */
        } else if (kakucho == 2) {
            if (high == *out) {
                *out = high;
            } else {
                *out &= high;
            }
        } else if (kakucho == 3) {
            if (high == *out) {
                *out = -1;
            } else if (high - 1 == *out) {
                *out = -2;
            } else {
                *out &= high;
            }
        }
    }
}
