#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Reads element index of event array id (elements may straddle 32-bit words) and applies its extension type. */
s32 EvtGetHairetsu(u16 id, s32 index)
{
    EvtHaichiInfo info;
    u32 bitPos;
    s32 bit;
    s32 split;
    u8 *src;
    u32 word;
    s32 i;
    s32 shift;
    s32 value;
    u8 width;
    s32 part;
    s32 high = -1;
    s8 kakucho;

    /* empty loop left by a compiled-out check: the scheduler moves no code across it */
    do {
    } while (0);
    GetHaichiInfo((HaichiInfo *)&info, id);
    bitPos = info.bits * index;
    bit = bitPos & 0x1F;
    src = (u8 *)&evtHensu[info.index + (bitPos >> 5)];
    if (info.bits + bit > 32) {
        split = 1;
    } else {
        split = 0;
    }
    if (info.bits == 1) {
        shift = 0;
        word = 0;
        for (i = 0; i < 4; i++, shift += 8) {
            word |= *src++ << shift;
        }
        return (word >> bit) & 1;
    }
    if (!split) {
        shift = 0;
        word = 0;
        for (i = 0; i < 4; i++, shift += 8) {
            word |= *src++ << shift;
        }
        part = (1 << info.bits) - 1;
        value = (word >> bit) & part;
    } else {
        width = 32 - bit;
        shift = 0;
        word = 0;
        for (i = 0; i < 4; i++, shift += 8) {
            word |= *src++ << shift;
        }
        value = (word & (((1 << width) - 1) << bit)) >> bit;
        part = width;
        width = info.bits - part;
        shift = 0;
        word = 0;
        for (i = 0; i < 4; i++, shift += 8) {
            word |= *src++ << shift;
        }
        value |= (word & ((1 << width) - 1)) << part;
    }
    kakucho = info.kakucho;
    if (kakucho == 0) {
        if ((value >> (info.bits - 1)) & 1) {
            value |= high << info.bits;
        }
    } else if (kakucho == 1) {
        /* raw unsigned field */
    } else if (kakucho == 2) {
        if (high == value) {
            value = high;
        } else {
            value &= high;
        }
    } else if (kakucho == 3) {
        if (high == value) {
            value = -1;
        } else if (value == 0) {
            value = -2;
        } else {
            value &= high;
        }
    }
    return value;
}
