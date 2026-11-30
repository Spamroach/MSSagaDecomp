#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3[5]; s32 unk8; u8 padC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; u8 pad18[4]; s32 top; u8 pad20[4]; s32 cursor; u8 pad28[4]; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
typedef struct SellistLayout { u8 pad0[0xD]; u8 prio; } SellistLayout;
extern SellistLayout D_005C76D8[];
extern WincmnFT4Data D_005C7B30[][18];
extern s32 D_005C7FE8[];
extern s32 D_00601B78[4][131];
extern u16 D_006023A8[4][131];
extern u8 D_006027D0[];
extern void func_00581168(SellistWork *work);
/* code */
/* Draws the item selection list: header, then two columns of item icons, names and counts. */
void func_0057F2D0(SellistWork *work)
{
    u8 colTbl[2];
    WincmnFT4Param param;
    u8 bright;
    u8 alpha;
    s32 line;
    s32 last;
    s32 slot;
    s32 oldCamera;
    s32 i;
    s32 top;
    s32 prim;
    s32 right;
    f32 x;
    f32 y;
    B3d2DDrawPrim *p;
    SellistLayout *layout;

    func_00581168(work);
    top = work->top;
    last = top + (work->count * 2 - 1);
    prim = D_005C7FE8[work->id] + 0xE;
    if (work->unk8 == 0) {
        for (i = top; i <= last; i++) {
            p = B3D_Get2DDrawPrim(prim++);
            p->unk8 &= 0xFFFE;
        }
        return;
    }
    alpha = work->unkD * 255 / 8;
    param.x = work->x + (s16)work->w / 2;
    param.y = work->y + (s16)work->h / 2;
    bright = work->unkE * 127 / 4 - 0x80;
    param.unk1C = 1.0f;
    slot = 2;
    colTbl[1] = bright;
    layout = D_005C76D8;
    colTbl[0] = colTbl[1] / 2;
    line = 0;
    param.alpha = alpha;
    param.prio = layout[work->id].prio;
    /* the original called it with the width and height unconverted */
    ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(work->x, work->y, work->w, work->h, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(layout[work->id].prio + 3);
    FSF_SetScale((s16)work->w / 2, (s16)work->h / 2, 1.0f);
    oldCamera = FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(bright, bright, bright, alpha);
    FSF_MoveFocus(1, 31.0f, 9.0f);
    FSF_Print("Item");
    for (i = top; i <= last; i++) {
        if (D_006023A8[work->id][i] == 0xFFFF) {
            slot++;
            p = B3D_Get2DDrawPrim(prim++);
            line += i & 1;
            p->unk8 &= 0xFFFE;
            continue;
        }
        if (D_00601B78[work->id][i] != 0) {
            param.bright = bright;
        } else {
            param.bright = bright >> 1;
        }
        param.primId = prim;
        param.data = &D_005C7B30[work->id][slot];
        slot++;
        p = B3D_Get2DDrawPrim(prim++);
        right = i & 1;
        p->unk28 = win_texHList[GLB_DATA->unk22FC[D_006023A8[work->id][i]].unk1E + 0xC];
        WINCMN_DrawFT4(&param);
        FSF_SetFontColor(colTbl[D_00601B78[work->id][i]], colTbl[D_00601B78[work->id][i]], colTbl[D_00601B78[work->id][i]], alpha);
        x = 31.0f;
        if (right) {
            x = 271.0f;
        }
        y = line * 0x18 + 0x2A;
        FSF_MoveFocus(1, x, y);
        FSF_Print("%s", &GLB_DATA->unk22FC[D_006023A8[work->id][i]]);
        FSF_SetRegion(right ? 0x1BE : 0xCE, 0x20, 1);
        x = 206.0f;
        if (right) {
            x = 446.0f;
        }
        line += right;
        FSF_MoveFocus(1, x, y);
        FSF_PrintNum(D_006027D0[i], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    FSF_ChangeCamera(oldCamera);
}
