#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; s16 unk8C; u8 pad8E[2]; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
typedef struct FmapNpcBlock { u8 pad0[0x10]; u16 cond[4]; u8 pad18[0x18]; s16 entryNum; s16 gateNum; FmapNpcEntry entry[1]; } FmapNpcBlock;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 FMAP_ChkID(s16 id);
extern s32 func_00534038(s32 handle);
extern void *func_00533FF8(s32 handle);
extern s32 func_00534040(s32 handle);
/* code */
/* Collects the ids of all NPCs of the current map whose id kind is 0 into `chara` (ids below 60 only) and `all`, each ended by -1. */
void func_00537A60(s16 *chara, s16 *all)
{
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    s32 handle;
    s16 i;

    handle = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88;
    for (; !func_00534038(handle); handle = func_00534040(handle)) {
        block = func_00533FF8(handle);
        npc = block->entry;
        for (i = 0; i < block->entryNum; i++) {
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                if (FMAP_ChkID(npc->id) == 0) {
                    if (chara != NULL && npc->id < 60) {
                        *chara++ = npc->id;
                    }
                    if (all != NULL) {
                        *all++ = npc->id;
                    }
                }
                break;
            }
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                npc = (FmapNpcEntry *)((u8 *)npc + 0xAC);
                break;
            case 3:
                npc = (FmapNpcEntry *)((u8 *)npc + 8);
                break;
            }
        }
    }
    if (chara != NULL) {
        *chara = -1;
    }
    if (all != NULL) {
        *all = -1;
    }
}
