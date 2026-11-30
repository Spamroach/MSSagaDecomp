#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3[5]; s32 unk8; u8 padC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 oldTop; s32 top; s32 oldCursor; s32 cursor; u8 pad28[4]; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
typedef struct SellistLayout { u8 pad0[0xD]; u8 prio; } SellistLayout;
extern SellistLayout D_005C76D8[];
extern s32 D_00601B78[4][131];
extern u16 D_006023A8[4][131];
extern void func_00581168(SellistWork *work);
/* code */
/* Draws the charge (boost attack) selection list: header, then one column of skill names with their cost. */
void func_00580248(SellistWork *work)
{
    u8 colTbl[2];
    s32 i;
    s32 last;
    s32 line;
    s32 oldCamera;
    u8 alpha;
    u8 bright;
    f32 y;

    func_00581168(work);
    if (work->unk8 != 0) {
        alpha = work->unkD * 255 / 8;
        bright = work->unkE * 127 / 4 - 0x80;
        colTbl[1] = bright;
        colTbl[0] = colTbl[1] / 2;
        line = 0;
        /* the original called it with the width and height unconverted */
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(work->x, work->y, work->w, work->h, 0);
        FSF_SetFont(1);
        FSF_SetCanning(-1);
        FSF_SetPriority((D_005C76D8 + work->id)->prio + 3);
        oldCamera = FSF_ChangeCamera(work->camera);
        FSF_SetFontColor(bright, bright, bright, alpha);
        FSF_MoveFocus(1, 31.0f, 9.0f);
        FSF_Print("Boost Attack");
        FSF_MoveFocus(1, 221.0f, 9.0f);
        FSF_Print("EN");
        last = work->top + work->count - 1;
        for (i = work->top; i <= last; i++) {
            if (D_006023A8[work->id][i] == 0xFFFF) {
                line++;
                continue;
            }
            FSF_SetFontColor(colTbl[D_00601B78[work->id][i]], colTbl[D_00601B78[work->id][i]], colTbl[D_00601B78[work->id][i]], alpha);
            y = line++ * 0x18 + 0x2A;
            FSF_MoveFocus(1, 21.0f, y);
            FSF_Print("%s", &GLB_DATA->unk12024[D_006023A8[work->id][i]]);
            FSF_SetRegion(0xCE, 0x20, 1);
            FSF_MoveFocus(1, 206.0f, y);
            FSF_PrintNum(GLB_DATA->unk12024[D_006023A8[work->id][i]].unk18, 0x4000);
            FSF_SetRegion(0, 0, 0);
        }
        FSF_ChangeCamera(oldCamera);
    }
}
