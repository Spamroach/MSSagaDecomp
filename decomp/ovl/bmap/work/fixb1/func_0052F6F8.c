#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern FmapBunkatsu FMAP_glb_bunkatsu[64];
typedef struct FmapTaskWork { u8 state; u8 flags; u16 unk2; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; union { s16 unk40[4]; struct { s16 pad40[2]; s16 unk44[2]; }; }; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; f32 unk6C; f32 unk70; f32 unk74; s16 unk78; u8 pad7A[2]; union { s32 unk7C; f32 moveDistance; }; s32 unk80; s32 unk84; f32 unk88; s16 unk8C; s16 unk8E; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; s16 unkF2; s8 unkF4; u8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; s16 unk106; s32 unk108; s16 unk10C[6]; } FmapTaskWork;
extern void func_0052F200(FmapBunkatsu *slot);
/* code */
/* Resets the split-load byte counter and steps every split-load slot once. */
void func_0052F6F8(void)
{
    u32 i;

    ((FmapTaskWork *)FMAP_glb_task_info->state)->unk108 = 0;
    for (i = 0; i < 64; i++) {
        func_0052F200(&FMAP_glb_bunkatsu[i]);
    }
}
