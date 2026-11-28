#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005C7300[];
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
extern u8 D_005C7268[];
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern Task *D_00601B58;
/* code */
/* Creates the draw prims of the info window frame. */
void func_0057C190(void)
{
    WinDrawInitParam param;

    param.unk0 = ((InfowWork *)D_00601B58->state)->camera;
    param.unk4 = 0x262;
    param.unk8 = 0x200;
    param.unkC = 0x22;
    param.unk10 = 5;
    param.unk14 = D_005C7300;
    param.unk18 = 0;
    param.unk1C = NULL;
    param.unk20 = (s32)D_005C7268;
    param.unk24 = 0;
    param.unk28 = 0;
    WIN_DrawInit(&param);
}
