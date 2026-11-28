#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
typedef struct FmapNpcBlock { u8 pad0[0x10]; u16 cond[4]; u8 pad18[0x18]; s16 entryNum; s16 gateNum; FmapNpcEntry entry[1]; } FmapNpcBlock;
typedef struct FmapGatePoint { s16 id; s16 gate; u8 pad4[0x10]; f32 rotY; u8 pad18[4]; } FmapGatePoint;
extern s32 func_00534038(s32 handle);
extern void *func_00533FF8(s32 handle);
extern s32 func_00534040(s32 handle);
/* code */
/* Searches the gate points (stored after the NPCs of each list) for one matching gate/id (-1 = any). */
FmapGatePoint *func_0052A3B8(s32 handle, s32 gate, s32 id)
{
    FmapNpcBlock *block;
    FmapGatePoint *gates;
    s16 i;

    for (; !func_00534038(handle); handle = func_00534040(handle)) {
        block = func_00533FF8(handle);
        gates = (FmapGatePoint *)&block->entry[block->entryNum];
        for (i = 0; i < block->gateNum; i++) {
            if ((gate == -1 || gates[i].gate == gate) && (id == -1 || gates[i].id == id)) {
                return &gates[i];
            }
        }
    }
    return NULL;
}
