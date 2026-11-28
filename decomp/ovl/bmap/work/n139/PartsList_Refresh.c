#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern s32 sobiChuItemCnt(s32 itemNo);
extern Task *D_0059AD74;
extern s32 D_0059AD84;
extern u16 D_005A5F18[];
extern u16 D_00657E60[];
extern s8 D_00658610[];
extern f32 D_006589E8;
extern s32 D_006589F0;
extern s32 D_006589F4;
extern s32 D_006589F8;
extern s32 D_006589FC;
extern s32 D_00658A00;
/* code */
/* Rebuilds the parts list after a change (stock counts) and refits its window and scroll position. */
s32 PartsList_Refresh(void)
{
    BmapWinWork *win;
    s32 item;
    s32 count;
    s32 i;
    s32 kind;

    win = (BmapWinWork *)D_0059AD74->state;
    D_006589F8 = 0;
    if (D_00658A00 == 1 || (u32)(D_006589FC - 1) >= 3) {
        D_00657E60[D_006589F8] = 0xFFFF;
        D_00658610[D_006589F8] = 1;
        D_006589F8++;
    }
    for (i = 0; i < 983; i++) {
        item = GLB_DATA->unk4[i];
        if (item != 0xFFFF && (s8)GLB_DATA->unk7B2[item] > 0) {
            if (GLB_DATA->unk22FC[item].unk1F == 2) {
                kind = GLB_DATA->unk22FC[item].unk20;
                if ((D_006589FC == 6 && GLB_DATA->unkF6A8[kind].unk0 >= D_006589FC) || D_006589FC == GLB_DATA->unkF6A8[kind].unk0) {
                    count = (s8)GLB_DATA->unk7B2[item] - sobiChuItemCnt(item);
                    if (count < 0) {
                        count = 0;
                    }
                    D_00657E60[D_006589F8] = item;
                    D_00658610[D_006589F8] = count;
                    D_006589F8++;
                }
            }
        }
    }
    D_006589F4 = (D_006589F8 >= 15) ? 14 : D_006589F8;
    win->unkA = D_006589F4 * 0x18 + 0x1E;
    if (D_006589F8 >= 15) {
        win->unk17 = 1;
        win->unk20 = D_005A5F18[0];
        win->unk22 = win->unk14 + (D_006589F4 - 1) * 0x18;
        D_006589E8 = (f32)win->unk22 / (f32)D_006589F8;
        win->unk18 = D_006589E8 * (f32)D_006589F4 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
        if (D_006589F8 < D_0059AD84 + D_006589F4) {
            D_0059AD84 = D_006589F8 - D_006589F4;
        }
    } else {
        D_0059AD84 = 0;
        win->unk17 = 0;
    }
    if (D_006589F8 == 0) {
        win->unkC = 0;
    } else if (D_006589F0 >= D_006589F8) {
        D_006589F0 = D_006589F8 - 1;
    }
    return 0;
}
