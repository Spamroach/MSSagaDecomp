#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern Task *D_00543920;
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
extern u8 D_0052EC20[];
extern u8 D_0052ECB8[];
extern char D_00543520[2][0x200];
/* code */
/* Draws the info window frame and its (scrolling) message. */
void func_00519850(InfowWork *work)
{
    WinDrawParam param;
    u8 alpha = work->fade * 255 / 8; /* open/close fade */
    u8 color = work->slide * 127 / 4 - 0x80; /* dimmed while suspended */
    s32 oldCamera;
    s32 i;

    param.unk0 = 0x262;
    param.unk4 = 5;
    param.unk8 = 0;
    param.unkC = 0xB;
    param.unk10 = 0x200;
    param.unk14 = 0x22;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x8A;
    param.unk24 = NULL;
    param.unk28 = (s32)D_0052EC20;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_0052ECB8;
    WIN_Draw(&param);
    if (work->hasMessage) {
        if (work->wait > 0) {
            work->wait--;
        }
        if (work->wait == 0) {
            work->scrollX[0] -= 2;
            work->scrollX[1] -= 2;
            if (work->scrollX[0] + work->width < 0) {
                work->scrollX[0] = work->scrollX[1] + work->width;
            }
            if (work->scrollX[1] + work->width < 0) {
                work->scrollX[1] = work->scrollX[0] + work->width;
            }
        }
        FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
        FSF_SetFont(0);
        FSF_SetPriority(0x8C);
        FSF_SetFontColor(color, color, color, alpha);
        oldCamera = FSF_ChangeCamera(work->camera);
        if (!work->regionPrint) {
            for (i = 0; i < work->lineCount; i++) {
                if (work->scrollX[i] <= 0x200) {
                    FSF_MoveFocus(1, work->scrollX[i], 6.0f);
                    FSF_Print("%s", D_00543520[i]);
                }
            }
        } else {
            FSF_SetRegion(0, 0x200, 2);
            FSF_MoveFocus(1, 0.0f, 6.0f);
            FSF_PrintRegion("%s", D_00543520[0]);
            FSF_SetRegion(0, 0, 0);
        }
        FSF_ChangeCamera(oldCamera);
    }
}
