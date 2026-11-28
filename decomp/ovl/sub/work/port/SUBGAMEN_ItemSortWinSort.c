#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void func_0068EC00(u16 *list, s32 lo, s32 hi);
typedef struct ItemSortItemRec { char name[0x1F]; u8 kind; u16 no; u8 pad22[2]; s32 unk24; } ItemSortItemRec;
typedef struct ItemSortWeaponRec { u8 type; u8 pad1[0xF]; s32 unk10; } ItemSortWeaponRec;
typedef struct ItemSortFixedData { s32 unk0; u16 list[0x3D7]; u8 pad7B2[0x1B4A]; ItemSortItemRec item[1002]; u8 padBF8C[0x1C]; u8 padBFA8[0x3700]; ItemSortWeaponRec weapon[1]; } ItemSortFixedData;
#define ITEMSORT_FIXED ((ItemSortFixedData *)0x01FDD000)
typedef struct ItemSortPartsRec { u8 type; u8 pad1[5]; } ItemSortPartsRec;
#define ITEMSORT_PARTS ((ItemSortPartsRec *)0x01FE8C95)
#define ITEMSORT_PARTS_TYPE(id) (ITEMSORT_PARTS[ITEMSORT_FIXED->item[id].no].type)
extern void func_0068ED30(u16 *src, s32 index, s32 count);
extern void sortItem_Aiueo(u16 *list, s32 left, s32 right);
extern void func_0068EAA0(u16 *list, s32 left, s32 right);
/* code */
/* Sorts the item list of the save data: modes 7/8 by name, modes 0-6 put that item group first. */
void SUBGAMEN_ItemSortWinSort(s32 mode)
{
    u16 list[0x3D7];
    u16 bucket[7][0x3D7];
    s32 count[7];
    s32 num;
    s32 i;
    s32 j;
    s32 group;
    s32 out;

    /* compact the list: drop the empty (0xFFFF) entries */
    out = 0;
    for (i = 0; i < 0x3D7; i++) {
        if (ITEMSORT_FIXED->list[i] != 0xFFFF) {
            list[out++] = ITEMSORT_FIXED->list[i];
        }
    }
    num = out;
    if (mode == 7) {
        sortItem_Aiueo(list, 0, num - 1);
        func_0068ED30(list, 0, num);
    } else if (mode == 8) {
        sortItem_Aiueo(list, 0, num - 1);
        func_0068EAA0(list, 0, num - 1);
        func_0068ED30(list, 0, num);
    } else {
        func_0068EC00(list, 0, num - 1);
        for (i = 0; i < 7; i++) {
            count[i] = 0;
        }
        /* distribute the items over the seven groups (the unused "out = 0" is needed for the match) */
        for (i = 0, out = 0; i < num; i++) {
            switch (ITEMSORT_FIXED->item[list[i]].kind) {
            case 0:
                if (ITEMSORT_PARTS_TYPE(list[i]) < 3) {
                    group = 0;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 3) {
                    group = 1;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 4 || ITEMSORT_PARTS_TYPE(list[i]) == 5) {
                    group = 2;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 6) {
                    group = 3;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 7) {
                    group = 3;
                }
                break;
            case 1:
                group = 4;
                break;
            case 2:
                group = 6;
                if (ITEMSORT_FIXED->weapon[ITEMSORT_FIXED->item[list[i]].no].type >= 6) {
                    group = 5;
                }
                break;
            }
            bucket[group][count[group]] = list[i];
            count[group]++;
        }
        /* write the chosen group first, then the others in order */
        out = 0;
        for (i = 0; i < count[mode]; i++) {
            ITEMSORT_FIXED->list[out++] = bucket[mode][i];
        }
        for (i = 0; i < 7; i++) {
            if (i != mode) {
                for (j = 0; j < count[i]; j++) {
                    ITEMSORT_FIXED->list[out++] = bucket[i][j];
                }
            }
        }
    }
    for (i = num; i < 0x3D7; i++) {
        ITEMSORT_FIXED->list[i] = 0xFFFF;
    }
}
