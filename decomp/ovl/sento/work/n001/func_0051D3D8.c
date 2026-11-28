#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Normalizes up to three dropped items: converts item kinds, merges duplicates and caps each stack at 99 in total. */
void func_0051D3D8(u16 *items, u16 *nums)
{
    s32 i;
    s32 have;

    for (i = 0; i < 3 && items[i] != 0xFFFF; i++) {
        if ((u32)(items[i] - 0x3B0) < 0x27) {
            items[i] -= 0x33;
            nums[i] = 5;
        } else {
            nums[i] = 1;
        }
    }
    if (i == 0) {
        return;
    }
    if (i == 2) {
        if (items[0] == items[1]) {
            nums[0] += nums[1];
            nums[1] = 0;
            items[1] = 0xFFFF;
        }
    } else if (i == 3) {
        if (items[0] == items[1]) {
            nums[0] += nums[1];
            nums[1] = 0;
            items[1] = 0xFFFF;
        }
        if (items[0] == items[2]) {
            nums[0] += nums[2];
            nums[2] = 0;
            items[2] = 0xFFFF;
        }
        if (items[1] == items[2] && items[1] != 0xFFFF) {
            nums[1] += nums[2];
            nums[2] = 0;
            items[2] = 0xFFFF;
        }
    }
    if (items[1] == 0xFFFF && items[2] != 0xFFFF) {
        items[1] = items[2];
        nums[1] = nums[2];
        items[2] = 0xFFFF;
        nums[2] = 0;
    }
    have = Naibu_GetItemKosu(items[0]);
    if (have + nums[0] >= 100) {
        nums[0] = 99 - have;
    }
    if (items[1] != 0xFFFF) {
        have = Naibu_GetItemKosu(items[1]);
        if (have + nums[1] >= 100) {
            nums[1] = 99 - have;
        }
    }
    if (items[2] != 0xFFFF) {
        have = Naibu_GetItemKosu(items[2]);
        if (have + nums[2] >= 100) {
            nums[2] = 99 - have;
        }
    }
}
