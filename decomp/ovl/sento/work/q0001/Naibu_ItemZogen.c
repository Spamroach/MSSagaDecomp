#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GlbItemBox { s32 unk0; u16 id[983]; s8 count[983]; } GlbItemBox;
#define GLB_ITEM_BOX ((GlbItemBox *)0x01FDD000)
/* code */
/* Adds num (may be negative) to the owned count of an item (99 at most) and keeps the item list in step: a new item goes into the first free slot, an item that runs out is taken out and the list closed up. */
void Naibu_ItemZogen(s32 itemArg, s32 num)
{
    u16 itemNo = itemArg;
    s32 i;
    s32 j;
    s32 total;
    u16 empty;

    if (GLB_ITEM_BOX->count[itemNo] <= 0) {
        if (num >= 0) {
            GLB_ITEM_BOX->count[itemNo] = num;
            for (i = 0; i < 983; i++) {
                if (GLB_ITEM_BOX->id[i] == 0xFFFF) {
                    GLB_ITEM_BOX->id[i] = itemNo;
                    break;
                }
            }
        }
    } else {
        total = GLB_ITEM_BOX->count[itemNo] + num;
        if (total >= 100) {
            GLB_ITEM_BOX->count[itemNo] = 99;
        } else if (total <= 0) {
            GLB_ITEM_BOX->count[itemNo] = 0;
            for (i = 0; i < 983; i++) {
                if (GLB_ITEM_BOX->id[i] == itemNo) {
                    for (j = i; j < 982 && GLB_ITEM_BOX->id[j] != 0xFFFF; j++) {
                        GLB_ITEM_BOX->id[j] = GLB_ITEM_BOX->id[j + 1];
                    }
                    /* The marker is assigned twice in a row: the dead first store keeps the loop
                       optimizer from sharing its register with the loop test's 0xFFFF. */
                    empty = 0;
                    empty = 0xFFFF;
                    GLB_ITEM_BOX->id[j] = empty;
                }
            }
        } else {
            GLB_ITEM_BOX->count[itemNo] = total;
        }
    }
}
