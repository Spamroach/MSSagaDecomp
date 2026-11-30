#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GameoverLetter { u8 unk0; u8 pad1; s16 unk2; u8 pad4[6]; } GameoverLetter;
typedef struct GameoverWork { u8 step; u8 unk1; s16 unk2; GameoverLetter letter[8]; s32 camera; s32 readId; s32 texture; } GameoverWork;
extern u8 D_005C7250[];
extern u8 D_005C7030[];
extern u8 D_005C7078[];
extern u8 D_005C7090[];
/* code */
/* Creates the game-over window prims and sets the loaded texture on the 16 letter prims. */
void func_0057AF20(void)
{
    WinDrawInitParam param;
    GameoverWork *work;
    s32 i;

    work = (GameoverWork *)win_pTask->state;
    param.unk0 = work->camera;
    param.unk4 = 0x2B3;
    param.unk8 = 0x200;
    param.unkC = 0x1C0;
    param.unk10 = 0x11;
    param.unk14 = D_005C7250;
    param.unk18 = (s32)D_005C7030;
    param.unk1C = D_005C7078;
    param.unk28 = (s32)D_005C7090;
    param.unk20 = 0;
    param.unk24 = 0;
    WIN_DrawInit(&param);
    for (i = 0; i < 8; i++) {
        ((WinQuadPrim *)B3D_Get2DDrawPrim(i + 0x2B4))->unk98 = work->texture;
        ((WinQuadPrim *)B3D_Get2DDrawPrim(i + 0x2BC))->unk98 = work->texture;
    }
}
