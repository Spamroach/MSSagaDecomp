#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
typedef struct ShopMenuWork { u8 state; u8 kind; u8 camera; s8 cursor; u8 count; u8 item[6]; u8 enable[6]; u8 pressButton; u8 pad12[2]; s32 shopNo; } ShopMenuWork;
extern s32 TownNaibu_TopMenuSelectChk(s8 kind, s8 shopNo, u8 *exist, u8 *enable);
extern s32 TownNaibu_GetYadoyaCredit(u8 no, s32 *credit);
extern Task *D_0059B5F4;
extern Task *D_0059B5F8;
extern s32 D_00658E40[2];
/* code */
/* Rebuilds the shop menu's item list from the town's available facilities and clamps the cursor. */
s32 ShopMenu_Refresh(void)
{
    ShopMenuWork *work;
    u8 sel[2];
    s32 i;

    if (D_0059B5F8 != NULL) {
        work = (ShopMenuWork *)D_0059B5F8->state;
        work->count = 0;
        for (i = 0; i < 6; i++) {
            work->item[i] = 0xFF;
        }
        TownNaibu_TopMenuSelectChk(work->kind, work->shopNo, &sel[0], &sel[1]);
        for (i = 0; i < 6; i++) {
            if ((sel[0] >> i) & 1) {
                work->item[work->count] = i;
                if ((sel[1] >> i) & 1) {
                    work->enable[work->count] = 1;
                } else {
                    work->enable[work->count] = 0;
                }
                work->count++;
            }
        }
        if (work->kind == 0) {
            TownNaibu_GetYadoyaCredit(work->shopNo, D_00658E40);
        }
        ((BmapWinWork *)D_0059B5F4->state)->unkC = work->count != 0;
        if (work->cursor >= work->count) {
            work->cursor = work->count - 1;
        }
        return 1;
    }
    return 0;
}
