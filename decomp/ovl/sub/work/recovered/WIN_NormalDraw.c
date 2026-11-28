#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
void WIN_NormalDraw(WinNormalParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 g4Count;
    s32 f4Count;

    typeNo = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    id = param->unk4;
    f4.bright = g4.bright = param->unk18;
    f4.unk1C = g4.scale = 1.0f;
    f4.alpha = g4.alpha = param->unk1C;
    f4.x = g4.x = param->unk8 + param->unk10 / 2;
    f4.y = g4.y = param->unkC + param->unk14 / 2;
    f4.prio = g4.prio = param->unk20;
    g4.offX = -param->unk10 / 2;
    g4.offY = -param->unk14 / 2;
    for (; i < 5; typeNo++, i++, id++) {
        switch (D_006A6BC0[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk38 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk3C + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        }
    }
}
