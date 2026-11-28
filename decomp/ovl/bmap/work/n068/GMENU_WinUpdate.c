#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct GmenuWinWork { u8 state; u8 ecapMode; u8 fade; u8 suspend; u8 unk4; s8 kind; u8 updated; u8 unk7; s16 dispLines; s16 itemCount; s16 unkC; s16 top; s16 unk10; s16 cursor; s32 result; s32 camera; } GmenuWinWork;
extern Task *D_00630EA8;
typedef struct GmenuNeedEntry { u16 itemNo; u16 need; } GmenuNeedEntry;
extern GmenuNeedEntry D_0058ED38[];
extern u8 D_0058EEC8[];
extern u16 D_00630EB0[40];
extern u8 D_00630F00[40];
extern u8 D_00630F28[40];
/* code */
/* Rebuilds the window's item list (held items or the kind's exchange list) and clamps scroll/cursor. */
void GMENU_WinUpdate(void)
{
    GmenuWinWork *work = (GmenuWinWork *)D_00630EA8->state;
    s32 count = 0;
    s32 i;

    if (work->ecapMode == 0) {
        for (i = 0; i < 983; i++) {
            u16 itemNo = GLB_DATA->unk4[i];

            if (itemNo != 0xFFFF && GLB_DATA->unk22FC[itemNo].unk1F == 0
                && GLB_DATA->unkBC94[GLB_DATA->unk22FC[itemNo].unk20].unk1 == 7
                && itemNo != 0x37B && itemNo != 0x37C && (s8)GLB_DATA->unk7B2[itemNo] != 0) {
                D_00630EB0[count] = itemNo;
                D_00630F00[count] = GLB_DATA->unk7B2[itemNo];
                if ((s8)GLB_DATA->unk7B2[itemNo] < 50) {
                    D_00630F28[count] = 0;
                } else {
                    D_00630F28[count] = 1;
                }
                count++;
            }
        }
        if (count == 0) {
            D_00630F28[0] = 0;
            D_00630EB0[0] = 0xFFFE;
            count = 1;
        }
    } else {
        for (i = 0; i < 7; i++) {
            u16 itemNo = D_0058ED38[D_0058EEC8[work->kind] * 7 + i].itemNo;

            if (itemNo == 0xFFFF) {
                break;
            }
            D_00630EB0[count] = itemNo;
            D_00630F00[count] = D_0058ED38[D_0058EEC8[work->kind] * 7 + i].need;
            if ((s8)GLB_DATA->unk7B2[D_00630EB0[count]] == 99) {
                D_00630F28[count] = 0;
            } else {
                D_00630F28[count] = 1;
            }
            count++;
        }
    }
    D_00630EB0[count] = 0xFFFF;
    D_00630F28[count] = 1;
    count++;
    for (i = count; i < 40; i++) {
        D_00630EB0[i] = 0xFFFF;
        D_00630F00[i] = 0;
        D_00630F28[i] = 0;
    }
    if (count >= 9) {
        work->dispLines = 8;
    } else {
        work->dispLines = count;
    }
    work->itemCount = count;
    if ((s16)count < work->top + work->dispLines) {
        work->unkC = work->top = count - work->dispLines;
    }
    if (work->dispLines - 1 < work->cursor) {
        work->unk10 = work->cursor = work->dispLines - 1;
    }
    work->updated = 1;
}
