#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
/* Adjust the owned count and compact the inventory when the last copy is removed. */
void Naibu_ItemZogen(u16 itemNo, s32 num)
{
    s32 i;
    s32 j;
#ifdef __mips__
    register u16 *ids __asm__("t0");
    s32 total;
    register u32 high __asm__("t2");
    u16 *next;
    s32 limit;
    register u16 none __asm__("t3");
#else
    u16 *ids;
    s32 total;
    u16 *next;
    s32 limit;
    u16 none;
#endif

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
#ifdef __mips__
            high = (u32)&GLB_ITEM_BOX->id[1] & 0xffff0000;
#endif
            GLB_ITEM_BOX->count[itemNo] = 0;
            i = 0;
            ids = GLB_ITEM_BOX->id;
#ifdef __mips__
            /* SN uses separate empty-slot constants for the comparison and the final store. */
            __asm__("ori %0,$0,0xffff\n\tori %1,$0,0xffff"
                    : "=r"(limit), "=r"(none), "+r"(high)
                    : "r"(ids), "r"(i), "m"(GLB_ITEM_BOX->count[itemNo]));
            next = (u16 *)(high | ((u32)&GLB_ITEM_BOX->id[1] & 0xffff));
#else
            limit = none = 0xffff;
            next = ids + 1;
#endif
            for (; i < 983; i++) {
                if (ids[i] == itemNo) {
                    j = i;
                    if (j < 982 && itemNo != limit) {
                        do {
                            next[j - 1] = next[j];
                            j++;
                        } while (j < 982 && next[j - 1] != 0xffff);
                    }
                    ids[j] = none;
                }
            }
        } else {
            GLB_ITEM_BOX->count[itemNo] = total;
        }
    }
}
