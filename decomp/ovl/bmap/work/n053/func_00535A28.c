#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; s32 unk8C; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapAnimBlend { u16 flags; s16 cur; s16 curSub; s16 next; s16 nextSub; s16 curExt; s16 nextExt; u8 padE[2]; f32 curTime; f32 curSpeed; f32 nextTime; f32 nextSpeed; f32 blendTime; f32 blend; s32 unk28; } FmapAnimBlend;
typedef struct FmapMdlBlock { u8 pad0[0x10]; s16 unk10; u16 unk12; s16 mapNo; u16 unk16; u8 pad18[2]; s16 unk1A; u8 pad1C[4]; s16 id; u8 pad22[0xA]; s16 unk2C; u8 pad2E[0x1E]; FmapAnimBlend anim; } FmapMdlBlock;
typedef struct FmapEncBlock { u8 pad0[0x18]; s16 mapNo; } FmapEncBlock;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern void *func_00533FF8(s32 handle);
extern s32 func_00534038(s32 handle);
extern s32 func_00534040(s32 handle);
/* code */
/* Counts the blocks of every list of the current map (models, hits, NPCs, events, encounters) that use split-model slot `no`. */
s16 func_00535A28(s16 no)
{
    FmapMapData *map;
    FmapMdlBlock *block;
    FmapEncBlock *enc;
    s32 handle;
    s16 count;

    count = 0;
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    for (handle = map->mdlList; !func_00534038(handle);) {
        block = func_00533FF8(handle);
        handle = func_00534040(handle);
        if (block->mapNo == no) {
            count++;
        }
    }
    for (handle = map->unk88; !func_00534038(handle);) {
        block = func_00533FF8(handle);
        handle = func_00534040(handle);
        if (block->mapNo == no) {
            count++;
        }
    }
    for (handle = map->hitList; !func_00534038(handle);) {
        block = func_00533FF8(handle);
        handle = func_00534040(handle);
        if (block->mapNo == no) {
            count++;
        }
    }
    for (handle = map->unk8C; !func_00534038(handle);) {
        block = func_00533FF8(handle);
        handle = func_00534040(handle);
        if (block->mapNo == no) {
            count++;
        }
    }
    for (handle = map->encList; !func_00534038(handle);) {
        enc = func_00533FF8(handle);
        handle = func_00534040(handle);
        if (enc->mapNo == no) {
            count++;
        }
    }
    return count;
}
