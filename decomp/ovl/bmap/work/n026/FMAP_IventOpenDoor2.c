#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; s16 unk106; u8 pad108[4]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 a1, s16 id, s32 a3);
extern s32 func_0052E820(void *anim, s16 id, s32 mode, f32 speed, f32 start);
/* code */
/* Opens door model `id` of the current map at once (fast animation, no sound). */
s32 FMAP_IventOpenDoor2(s16 id)
{
    u8 *mdl;

    if ((u32)(id - 0xAF0) >= 0x222) {
        return 0;
    }
    mdl = FMAP_MdlSerch(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList, -1, id, -1);
    if (mdl != NULL) {
        func_0052E820(mdl + 0x4C, id, 1, 1000.0f, 0.0f);
    }
    return 1;
}
