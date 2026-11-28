#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
typedef struct FmapNpcBlock { u8 pad0[0x10]; u16 cond[4]; u8 pad18[0x18]; s16 entryNum; s16 gateNum; FmapNpcEntry entry[1]; } FmapNpcBlock;
extern s32 func_00534038(s32 handle);
extern void *func_00533FF8(s32 handle);
extern s32 func_00534040(s32 handle);
/* code */
/* Searches the NPC lists from `handle` on for an NPC matching flags/msNo/id/objStart (-1 = any); returns it or 0. */
s32 func_0052A270(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart)
{
    FmapNpcBlock *block;
    FmapNpcEntry *npc;
    s16 i;

    for (; !func_00534038(handle); handle = func_00534040(handle)) {
        block = func_00533FF8(handle);
        npc = block->entry;
        for (i = 0; i < block->entryNum; i++) {
            switch (npc->type) {
            case 0:
            case 1:
            case 2:
                if ((flags == -1 || (npc->flags & ~0x8000) == flags)
                    && (msNo == -1 || npc->msNo == msNo)
                    && (id == -1 || npc->id == id)
                    && (objStart == -1 || npc->objStart == objStart)) {
                    return (s32)npc;
                }
                break;
            case 3:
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
    return 0;
}
