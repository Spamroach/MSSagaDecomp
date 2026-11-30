#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntanalysewWork { u8 state; u8 zeneiNum; u8 koeiNum; u8 pad3; s32 unk4; s16 unk8; s16 unkA; s32 unkC; s32 unk10; s32 unk14; u32 lastVsync; } SntanalysewWork;
extern WincmnLinkF4 D_005C6A00[];
extern WincmnLinkFT4 D_005C6D18[];
extern u8 D_005C6D58[];
extern void SNTALLW_DrawFontPlayerInfo(s32 no, f32 x, f32 y);
/* code */
/* Draws the all-units window: the front-line panel, then the rear panel (if any), hiding unused rows, then the unit texts. */
void func_00578F20(SntanalysewWork *work)
{
    WincmnF4Param f4;
    WincmnFT4Param ft4;
    s32 bright;
    s32 alpha;
    s32 id;
    s32 i;
    s32 j;
    s32 typeNo;
    s32 f4Count;
    s32 ft4Count;
    s32 oldCamera;
    s32 y;
    B3d2DDrawPrim *prim;

    bright = work->unk8 * 127 / 4 + 0x80;
    y = work->zeneiNum * 21 + 0x38;
    alpha = work->unkA * 255 / 8;
    f4.bright = ft4.bright = bright;
    ft4.unk1C = 1.0f;
    f4.alpha = ft4.alpha = alpha;
    ft4.x = 0x100;
    f4.unk1C = 1.0f;
    ft4.y = y;
    f4.x = 0x100;
    f4.y = y;
    ft4.prio = 0x9E;
    f4.prio = 0x9E;

    id = 0x267;
    typeNo = 0;
    f4Count = 0;
    ft4Count = 0;
    for (i = 0; i < 24; i++) {
        switch (D_005C6D58[typeNo]) {
        case 0:
            f4.data = (WincmnF4Data *)&D_005C6A00[f4Count++];
            f4.primId = id;
            WINCMN_DrawF4(&f4);
            break;
        case 2:
            ft4.data = (WincmnFT4Data *)&D_005C6D18[ft4Count++];
            ft4.primId = id;
            WINCMN_DrawFT4(&ft4);
            break;
        }
        typeNo++;
        id++;
    }
    id = 0x26D;
    for (i = 0; i < 3 - work->zeneiNum; i++) {
        prim = B3D_Get2DDrawPrim(id--);
        prim->unk8 &= ~1;
    }
    id = 0x27E;
    for (i = 0; i < 3 - work->zeneiNum; i++) {
        for (j = 0; j < 5; j++) {
            prim = B3D_Get2DDrawPrim(id--);
        prim->unk8 &= ~1;
        }
    }
    B3D_Get2DDrawPrim(0x267)->unk30 = work->zeneiNum * 42 + 18;
    id = 0x268;
    for (i = 0; i < 2; i++) {
        B3D_Get2DDrawPrim(id++)->unk30 = work->zeneiNum * 42 + 2;
    }

    if (work->koeiNum != 0) {
        f4.x = ft4.x = 0x100;
        f4.y = ft4.y = work->koeiNum * 21 + 0xC8;
        id = 0x27F;
        typeNo = 24;
        f4Count = 22;
        ft4Count = 2;
        for (i = 0; i < 24; i++) {
            switch (D_005C6D58[typeNo]) {
            case 0:
                f4.data = (WincmnF4Data *)&D_005C6A00[f4Count++];
                f4.primId = id;
                WINCMN_DrawF4(&f4);
                break;
            case 2:
                ft4.data = (WincmnFT4Data *)&D_005C6D18[ft4Count++];
                ft4.primId = id;
                WINCMN_DrawFT4(&ft4);
                break;
            }
            typeNo++;
            id++;
        }
        for (i = 0; i < 24; i++) {
            switch (D_005C6D58[typeNo]) {
            case 0:
                f4.data = (WincmnF4Data *)&D_005C6A00[f4Count++];
                f4.primId = id;
                WINCMN_DrawF4(&f4);
                break;
            case 2:
                ft4.data = (WincmnFT4Data *)&D_005C6D18[ft4Count++];
                ft4.primId = id;
                WINCMN_DrawFT4(&ft4);
                break;
            }
            typeNo++;
            id++;
        }
        id = 0x285;
        for (i = 0; i < 3 - work->koeiNum; i++) {
            prim = B3D_Get2DDrawPrim(id--);
        prim->unk8 &= ~1;
        }
        id = 0x296;
        for (i = 0; i < 3 - work->koeiNum; i++) {
            for (j = 0; j < 5; j++) {
                prim = B3D_Get2DDrawPrim(id--);
        prim->unk8 &= ~1;
            }
        }
        B3D_Get2DDrawPrim(0x27F)->unk30 = work->koeiNum * 42 + 18;
        id = 0x280;
        for (i = 0; i < 2; i++) {
            B3D_Get2DDrawPrim(id++)->unk30 = work->koeiNum * 42 + 2;
        }
    }

    FSF_SetDispArea(8, 0x2F, 0x1F0, work->zeneiNum * 42 + 18, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xA0);
    FSF_SetFontColor(bright, bright, bright, alpha);
    oldCamera = FSF_ChangeCamera(work->unk14);
    for (i = 0; i < work->zeneiNum; i++) {
        SNTALLW_DrawFontPlayerInfo(i, 2.0f, i * 42 + 16);
    }
    FSF_ChangeCamera(oldCamera);

    FSF_SetDispArea(8, 0xBF, 0x1F0, work->koeiNum * 42 + 18, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetScale(0xF8, work->koeiNum * 21 + 9, f4.unk1C);
    FSF_SetPriority(0xA0);
    FSF_SetFontColor(bright, bright, bright, alpha);
    oldCamera = FSF_ChangeCamera(work->unk14);
    for (i = 0; i < work->koeiNum; i++) {
        SNTALLW_DrawFontPlayerInfo(i + 3, 2.0f, i * 42 + 16);
    }
    FSF_ChangeCamera(oldCamera);
}
