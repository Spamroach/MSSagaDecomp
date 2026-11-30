#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3; s32 unk4; s32 unk8; u8 unkC; u8 unkD; u8 unkE; u8 padF; s32 count; s32 total; s32 unk18; s32 top; s32 unk20; s32 cursor; s16 unk28; s16 unk2A; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern Task *D_00601B68[4];
extern WincmnLinkF4 D_005C7710[4][8];
extern WincmnLinkG4 D_005C7950[4][4];
extern WincmnFT4Data D_005C7B30[][18];
extern WincmnTexRect D_005C7FB0[];
extern u8 D_005C7FC8[30];
extern s32 D_005C7FE8[];
/* code */
/* Draws the window frame of selection list `id`, sized to the list's current height. */
void func_00580F08(u8 id)
{
    SellistWork *work;
    WincmnLinkFT4 *ft4;
    s32 f4No;
    s32 g4No;
    s32 savedCam;
    s32 primId;
    s32 i;
    s32 n;
    s32 ft4No;

    n = 0;
    work = (SellistWork *)D_00601B68[id]->state;
    ft4No = 0;
    g4No = 0;
    f4No = 0;
    savedCam = win_camH;
    win_camH = work->camera;
    D_005C7710[id][0].h = work->h;
    D_005C7710[id][1].h = work->h - 4;
    D_005C7710[id][2].h = work->h - 4;
    primId = D_005C7FE8[id];
    D_005C7710[id][4].y = work->h - 2;
    D_005C7950[id][2].y = work->h - 10;
    for (i = 0; i < 30; i++) {
        switch (D_005C7FC8[n]) {
        case 0:
            WINCMN_drawLinkF4(&D_005C7710[id][f4No++], primId, -(s16)work->w / 2, -(s16)work->h / 2);
            break;
        case 1:
            WINCMN_drawLinkG4(&D_005C7950[id][g4No++], primId);
            break;
        case 2:
            ft4 = &((WincmnLinkFT4 *)D_005C7B30[id])[ft4No++];
            WINCMN_drawLinkFT4(&D_005C7FB0[ft4->unk4], ft4, primId, -(s16)work->w / 2, -(s16)work->h / 2);
            break;
        }
        n++;
        primId++;
    }
    win_camH = savedCam;
}
