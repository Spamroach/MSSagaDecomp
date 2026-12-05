#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3; s32 unk4; s32 unk8; s8 unkC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 oldTop; s32 top; s32 oldCursor; s32 cursor; s16 unk28; s16 unk2A; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
typedef struct SellistLayout { s16 x; s16 y; u16 w; u16 h; u8 pad8[4]; u8 unkC; u8 prio; } SellistLayout;
extern SellistLayout D_005C76D8[];
extern WincmnLinkF4 D_005C7710[4][8];
extern WincmnLinkG4 D_005C7950[4][4];
extern WincmnFT4Data D_005C7B30[][18];
extern u8 D_005C7FC8[30];
extern s32 D_005C7FE8[];
extern void func_00581990(SellistWork *work);
extern void func_00581AE0(SellistWork *work);
/* code */
/* Draws the window frame of a selection list and its scroll bar, or hides the frame when the list is hidden. */
void func_00581168(SellistWork *work)
{
    WincmnFT4Param ft4;
    WincmnF4Param f4;
    WincmnG4Param g4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 g4Count;
    s32 f4Count;
    s32 ft4Count;
    B3d2DDrawPrim *prim;
    s32 step;

    if (work->unk8 == 0) {
        typeNo = 0;
        i = 0;
        id = D_005C7FE8[work->id];
        for (; i < 14; typeNo++, i++, id++) {
            switch (D_005C7FC8[typeNo]) {
            case 0:
            case 2:
                prim = B3D_Get2DDrawPrim(id);
                prim->unk8 &= ~1;
                break;
            case 1:
                B3D_Get2DDrawPrim(id)->unk8 &= ~1;
                break;
            }
        }
        return;
    }
    typeNo = 0;
    g4Count = 0;
    f4Count = 0;
    ft4Count = 0;
    i = 0;
    id = D_005C7FE8[work->id];
    f4.bright = g4.bright = ft4.bright = (s8)work->unkE * 0x7F / 4 + 0x80;
    f4.unk1C = g4.scale = ft4.unk1C = 1.0f;
    f4.alpha = g4.alpha = ft4.alpha = (s8)work->unkD * 0xFF / 8;
    f4.x = g4.x = ft4.x = work->x + (s16)work->w / 2;
    f4.y = g4.y = ft4.y = work->y + (s16)work->h / 2;
    f4.prio = g4.prio = ft4.prio = D_005C76D8[work->id].prio;
    g4.offX = -(s16)work->w / 2;
    g4.offY = -(s16)work->h / 2;
    for (; i < 14; typeNo++, i++, id++) {
        switch (D_005C7FC8[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)&D_005C7710[work->id][f4Count++];
            WINCMN_DrawF4(&f4);
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)&D_005C7950[work->id][g4Count++];
            WINCMN_DrawG4(&g4);
            break;
        case 2:
            ft4.primId = id;
            ft4.data = &D_005C7B30[work->id][ft4Count++];
            WINCMN_DrawFT4(&ft4);
            break;
        }
    }
    if (D_005C76D8[work->id].unkC == 1) {
        func_00581990(work);
    } else {
        func_00581AE0(work);
    }
    if (work->count >= work->total) {
        prim = B3D_Get2DDrawPrim(D_005C7FE8[work->id] + 8);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(D_005C7FE8[work->id] + 10);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(D_005C7FE8[work->id] + 9);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(D_005C7FE8[work->id] + 12);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(D_005C7FE8[work->id] + 13);
        prim->unk8 &= ~1;
    } else {
        step = (work->unk28 - work->unk2A) * (work->top / D_005C76D8[work->id].unkC) / (work->total - work->count);
        B3D_Get2DDrawPrim(D_005C7FE8[work->id] + 10)->unk34 =
            -(D_005C7710[work->id][7].y + -(s16)work->h / 2 + step);
    }
}
