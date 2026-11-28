#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 func_694CC8(s32 itemNo);
extern void func_694CE0(s32 itemNo, s32 num);
/* code */
/* Adds num (may be negative) of an item, clamped to 0..99; returns how many were really moved or -1. */
s32 MMSF_ApplyItemCount(u16 itemNo, s32 num)
{
    s32 have;
    s32 total;

    if (itemNo == 0xFFFF) {
        return -1;
    }
    have = func_694CC8(itemNo);
    total = have + num;
    if (have >= 99 && num > 0) {
        return -1;
    }
    if (total >= 100) {
        num = 99 - have;
    } else if (total < 0) {
        num = -have;
    }
    func_694CE0(itemNo, num);
    return num < 0 ? -num : num;
}
