#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[3]; s16 animNo; s16 animHandle; s16 texNo; s16 texHandle; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; s16 animeInit; s16 mdlTexNo; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[4]; s32 animSize; s32 texSize; s32 visible; } FmapModelObj;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern void *func_00533FF8(s32 handle);
extern s32 func_00534038(s32 handle);
extern s32 func_00534040(s32 handle);
/* code */
/* Returns the animation handle (with the anim's bit 15) of the current map's model using animation anim, or -1. */
s16 FMAP_AnHandleSerch(s16 anim)
{
    s32 list;
    FmapModelObj *obj;

    if (anim == -1) {
        return -1;
    }
    anim &= 0x7FFF;
    list = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList;
    for (; func_00534038(list) == 0; list = func_00534040(list)) {
        obj = func_00533FF8(list);
        if ((obj->animNo & 0x7FFF) == anim) {
            return obj->animHandle | (obj->animNo & 0x8000);
        }
    }
    return -1;
}
