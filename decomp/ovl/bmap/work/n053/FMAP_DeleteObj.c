#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; s32 unk8C; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
typedef struct FmapNpcBlock { u8 pad0[0x10]; u16 cond[4]; u8 pad18[0x18]; s16 entryNum; s16 gateNum; FmapNpcEntry entry[1]; } FmapNpcBlock;
typedef struct FmapAnimBlend { u16 flags; s16 cur; s16 curSub; s16 next; s16 nextSub; s16 curExt; s16 nextExt; u8 padE[2]; f32 curTime; f32 curSpeed; f32 nextTime; f32 nextSpeed; f32 blendTime; f32 blend; s32 unk28; } FmapAnimBlend;
typedef struct FmapMdlBlock { u8 pad0[0x10]; s16 unk10; u16 unk12; s16 mapNo; u16 unk16; u8 pad18[2]; s16 unk1A; u8 pad1C[4]; s16 id; u8 pad22[0xA]; s16 unk2C; u8 pad2E[0x1E]; FmapAnimBlend anim; } FmapMdlBlock;
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[3]; s16 animNo; s16 animHandle; s16 texNo; s16 texHandle; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; u8 pad2C[4]; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[0xC]; s32 visible; } FmapModelObj;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 FMAP_ChkID(s16 id);
extern void *func_00533FF8(s32 handle);
extern s32 func_00534038(s32 handle);
extern s32 func_00534040(s32 handle);
extern void func_005340C8(s32 *list, s32 handle);
extern void FMAP_NpcDelete(FmapNpcBlock *block);
extern void func_00533CF0(s32 handle);
extern s16 func_00535A28(s16 no);
extern void func_0052F780(s16 objNo, s32 arg1);
extern void func_0052DF90(FmapModelObj *obj);
/* code */
/* Deletes map object `id`: its NPC entry (or the whole NPC block), or the models that belong to it. */
void FMAP_DeleteObj(s16 id)
{
    FmapMapData *map;
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    FmapNpcEntry *found;
    s32 handle;
    s32 mdlHandle;
    s32 hit;
    s16 i;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    switch (FMAP_ChkID(id)) {
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 8:
    case 10:
    case 12:
        hit = 0;
        for (handle = map->unk88; !func_00534038(handle);) {
            block = func_00533FF8(handle);
            handle = func_00534040(handle);
            npc = block->entry;
            for (i = 0; i < block->entryNum; i++) {
                switch (npc->type) {
                case 0:
                case 1:
                case 2:
                    found = npc;
                    if (npc->id == id) {
                        hit = 1;
                    }
                    break;
                }
                if (hit) {
                    /* entryNum and gateNum read as one word: a block with this single entry and no gates */
                    if (*(s32 *)&block->entryNum == 1) {
                        func_005340C8(&map->unk88, (s32)block);
                        FMAP_NpcDelete(block);
                        func_00533CF0((s32)block);
                    } else {
                        found->flags |= 0x8000;
                    }
                    break;
                }
                switch (npc->type) {
                case 0:
                case 1:
                case 2:
                    npc++;
                    break;
                }
            }
            if (hit) {
                break;
            }
        }
        break;
    case 7:
        /* the model list is walked with the same pointer variable (npc) as the NPC entries */
        for (mdlHandle = map->mdlList; !func_00534038(mdlHandle);) {
            npc = func_00533FF8(mdlHandle);
            mdlHandle = func_00534040(mdlHandle);
            if ((((FmapMdlBlock *)npc)->unk16 & 0x7FFF) == id) {
                if (func_00535A28(((FmapMdlBlock *)npc)->mapNo) == 1) {
                    func_0052F780(((FmapMdlBlock *)npc)->mapNo, -1);
                } else {
                    func_005340C8(&map->mdlList, (s32)npc);
                    func_0052DF90((FmapModelObj *)npc);
                    func_00533CF0((s32)npc);
                }
            }
        }
        break;
    }
}
