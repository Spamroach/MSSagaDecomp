#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; s16 unk8C; u8 pad8E[2]; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
extern s32 FMAP_ChkID(s16 id);
/* code */
/* Turns off the player's free movement: resets the move targets to the current state and takes over the start ids. */
void FMAP_DisebleKorijyon(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s16 i;

    work->unk98 = work->unk90 = work->unk8C = work->unk48[0];
    work->unk94 = -4.0f;
    if (FMAP_ChkID(work->unk40[2]) == 0xD) {
        work->unk98 = work->unk40[2];
    } else {
        for (i = 0; i < 1; i++) {
            work->unk9A[i] = work->unk40[2 + i];
        }
    }
}
