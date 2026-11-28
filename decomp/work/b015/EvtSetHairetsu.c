#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Writes value into element index of event array id (elements may straddle two 32-bit words). */
void EvtSetHairetsu(u16 id, s32 index, s32 value)
{
    EvtHaichiInfo info;
    u32 bitPos;
    s32 bit;
    s32 split;
    s32 *word;
    s32 width;
    s32 lowWidth;
    s32 lo;
    s32 hi;

    /* empty loop left by a compiled-out check: the scheduler moves no code across it */
    do {
    } while (0);
    GetHaichiInfo((HaichiInfo *)&info, id);
    bitPos = info.bits * index;
    bit = bitPos & 0x1F;
    if (info.bits + bit > 32) {
        split = 1;
    } else {
        split = 0;
    }
    word = &evtHensu[info.index + (bitPos >> 5)];
    if (info.bits == 1) {
        if (value == 0) {
            *word &= ~(1 << bit);
        } else {
            *word |= 1 << bit;
        }
    } else if (info.bits < 32) {
        if (!split) {
            *word &= ~(((1 << info.bits) - 1) << bit);
            *word |= (value & ((1 << info.bits) - 1)) << bit;
        } else {
            lo = word[0];
            hi = word[1];
            width = 32 - bit;
            word[0] = (lo & ~(((1 << width) - 1) << bit)) | ((value & ((1 << width) - 1)) << bit);
            lowWidth = width;
            width = info.bits - width;
            word[1] = (hi & ~((1 << width) - 1)) | ((value & (((1 << width) - 1) << lowWidth)) >> lowWidth);
        }
    } else {
        *word = value;
    }
}
