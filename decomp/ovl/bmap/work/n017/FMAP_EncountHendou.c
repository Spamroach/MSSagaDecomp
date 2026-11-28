#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; f32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
/* code */
/* Sets the encounter rate modifiers in the game data (count 0 restores the defaults). */
void FMAP_EncountHendou(s16 arg0, s16 arg1, s16 count, s16 flags)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;

    if (work != NULL) {
        work->unk74 = 0;
    }
    if (count == 0) {
        GLB_DATA->unk22D20 = 0;
        GLB_DATA->unk22D1E = 100;
        GLB_DATA->unk22D1C = 0;
        GLB_DATA->unk22D1A = 100;
    } else {
        GLB_DATA->unk22D1E = arg0;
        GLB_DATA->unk22D1A = arg1;
        GLB_DATA->unk22D1C = count;
        GLB_DATA->unk22D20 = flags & 0x7F;
    }
}
