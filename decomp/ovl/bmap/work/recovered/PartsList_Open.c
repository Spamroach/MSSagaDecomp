#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapWinWork { u8 unk0; u8 unk1; u8 unk2; u8 unk3; s16 unk4; s16 unk6; u16 unk8; u16 unkA; u8 unkC; u8 padD; s16 unkE; s16 unk10; s16 unk12; s16 unk14; u8 unk16; u8 unk17; f32 unk18; f32 unk1C; s16 unk20; s16 unk22; s32 unk24; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 unk33; } BmapWinWork;
extern Task *func_6A3E28(s32 priority);
extern s32 sobiChuItemCnt(s32 itemNo);
extern s32 win_texHIdxList[];
extern void func_0057DA70(Task *task);
extern Task *D_0059AD70;
extern Task *D_0059AD74;
extern s32 D_0059AD7C;
extern s32 D_0059AD84;
extern s32 D_0059AD88;
extern s32 D_0059AD8C;
extern s32 D_0059AD90;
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
/* Opens the parts list for one MS parts slot: builds the list of fitting parts in stock and its window. */
s32 PartsList_Open(s32 slot, s32 ms, s32 camera)
{
    u8 kindTbl[9] = { 6, 6, 6, 6, 4, 5, 2, 3, 1 };
    Task *task;
    BmapWinWork *win;
    B3d2DDrawPrim *prim;
    u16 equipped;
    s32 item;
    s32 count;
    s32 i;
    s32 kind;

    D_0059AD7C = 1;
    D_0059AD78 = 3;
    D_006589F0 = 0;
    D_0059AD84 = 0;
    D_006589FC = kindTbl[slot];
    D_00658A00 = ms < 0;
    D_0059AD70 = SYS_RgstTask(func_0057DA70, 1, (u16)D_0059AD90);
    D_006589F8 = 0;
    if (D_00658A00 == 0) {
        if (slot >= 0 && slot < 4) {
            /* weapon slots unk52[6..9], addressed from unit 0 (gives the original's operand order) */
            equipped = *(u16 *)((u8 *)&GLB_DATA->unk1DA8[0].unk52[6] + (ms * sizeof(GlbRec1DA8) + slot * 2));
        } else if (slot == 4) {
            equipped = GLB_DATA->unk1DA8[ms].unk52[1];
        } else if (slot == 5) {
            equipped = GLB_DATA->unk1DA8[ms].unk52[2];
        } else if (slot == 6) {
            equipped = GLB_DATA->unk1DA8[ms].unk52[3];
        } else if (slot == 7) {
            equipped = GLB_DATA->unk1DA8[ms].unk52[4];
        } else if (slot == 8) {
            equipped = GLB_DATA->unk1DA8[ms].unk52[5];
        }
    } else {
        if (slot >= 0 && slot < 4) {
            equipped = *(u16 *)((u8 *)&GLB_DATA->unkBD8[0].unk20[6] + (~ms * sizeof(GlbRecBD8) + slot * 2));
        } else if (slot == 4) {
            equipped = GLB_DATA->unkBD8[~ms].unk20[1];
        } else if (slot == 5) {
            equipped = GLB_DATA->unkBD8[~ms].unk20[2];
        } else if (slot == 6) {
            equipped = GLB_DATA->unkBD8[~ms].unk20[3];
        } else if (slot == 7) {
            equipped = GLB_DATA->unkBD8[~ms].unk20[4];
        } else if (slot == 8) {
            equipped = GLB_DATA->unkBD8[~ms].unk20[5];
        }
    }
    if ((D_00658A00 == 1 || (u32)(D_006589FC - 1) >= 3) && equipped != 0xFFFF) {
        D_00657E60[D_006589F8] = 0xFFFF;
    } else {
        D_00657E60[D_006589F8] = 0xFFFE;
    }
    D_00658610[D_006589F8] = 1;
    D_006589F8++;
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
                    if (count != 0) {
                        D_00657E60[D_006589F8] = item;
                        D_00658610[D_006589F8] = count;
                        D_006589F8++;
                    }
                }
            }
        }
    }
    D_006589F4 = (D_006589F8 >= 15) ? 14 : D_006589F8;
    task = func_6A3E28(D_0059AD90 - 1);
    win = (BmapWinWork *)task->state;
    D_0059AD74 = task;
    win->unk0 = 0;
    win->unk1 = 100;
    win->unk2 = 100;
    win->unk3 = 1;
    win->unk4 = 0x101;
    win->unk6 = 0x38;
    win->unk8 = 0xF7;
    win->unkA = D_006589F4 * 0x18 + 0x1E;
    win->unk33 = 1;
    if (D_006589F8 > 0) {
        win->unkC = 1;
        win->unkE = 6;
        win->unk10 = 0x10;
        win->unk12 = 0xE6;
        win->unk14 = 0x16;
        win->unk16 = 100;
    } else {
        win->unkC = 0;
    }
    win->unk32 = 1;
    if (D_006589F8 >= 15) {
        win->unk17 = 1;
        win->unk20 = D_005A5F18[0];
        win->unk1C = 0.0f;
        win->unk22 = win->unk14 + (D_006589F4 - 1) * 0x18;
        D_006589E8 = (f32)win->unk22 / (f32)D_006589F8;
        win->unk18 = D_006589E8 * (f32)D_006589F4 - 8.0f;
        if (win->unk18 < 2.0f) {
            win->unk18 = 2.0f;
        }
    } else {
        win->unk17 = 0;
    }
    win->unk24 = D_0059AD8C;
    win->unk28 = 1;
    win->unk2C = camera;
    win->unk30 = D_0059AD88 + 0xE;
    for (i = 0; i < 14; i++) {
        prim = B3D_Get2DDrawPrim(D_0059AD88 + i);
        prim->unk8 = 0x100;
        prim->unkC = camera;
        prim->unkF = 3;
        prim->unkD = 1;
        prim->unkE = D_0059AD8C + 4;
        prim->color.r = 0xFF;
        prim->color.g = 0xFF;
        prim->color.b = 0xFF;
        prim->color.a = 0xFF;
        prim->unk28 = win_texHList[win_texHIdxList[83]];
        prim->unk2A = 0;
        prim->unk2C = 0;
        prim->unk2E = 0x14;
        prim->unk30 = 0x14;
        prim->unk32 = 0;
        prim->unk34 = 0;
        prim->unk38 = 1.0f;
        prim->unk3C = 0;
        prim->x = (f32)(win->unk4 + 6);
        prim->y = (f32)(win->unk6 + 0x10 + i * 0x18);
        prim->unk48 = ourGlobals.zBufferNear;
        B3D_Link2DDrawPrim(D_0059AD88 + i);
    }
    return 0;
}
