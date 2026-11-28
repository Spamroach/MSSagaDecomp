#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoItemStock { s32 itemNo; s32 kosu; } SentoItemStock;
/* code */
/* Checks which of three items (0xFFFF = none) can still be carried (fewer than 99 in stock, counting duplicates); result[i] = 1 or -1, returns how many can. */
s32 SentoNaibu_ItemShojiKanoChk(u16 *items, s8 *result)
{
    SentoItemStock stock[3];
    s32 count;
    s32 found;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        if (items[i] == 0xFFFF) {
            stock[i].itemNo = -1;
            stock[i].kosu = -1;
        } else {
            stock[i].itemNo = items[i];
            stock[i].kosu = NAIBU_DATA->itemKosu[items[i]];
        }
    }
    count = 0;
    for (i = 0; i < 3; i++) {
        if (items[i] == 0xFFFF) {
            result[i] = -1;
            continue;
        }
        found = 0;
        for (j = i; j < 3; j++) {
            if (stock[j].itemNo >= 0 && (u32)stock[j].kosu < 99 && stock[j].itemNo == items[i]) {
                found = 1;
                stock[j].kosu++;
            }
        }
        if (found) {
            result[i] = 1;
            count++;
        } else {
            result[i] = -1;
        }
    }
    return count;
}
