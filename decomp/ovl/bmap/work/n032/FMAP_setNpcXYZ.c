#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
/* code */
/* Moves an NPC to (x, y, z) and marks its position as changed (flag 0x200). */
void FMAP_setNpcXYZ(FmapNpcEntry *npc, f32 x, f32 y, f32 z)
{
    if (npc == NULL) {
        return;
    }
    switch (npc->type) {
    case 0:
    case 1:
    case 2:
        npc->pos[0] = x;
        npc->flags2 |= 0x200;
        npc->pos[1] = y;
        npc->pos[2] = z;
        break;
    case 3:
        break;
    }
}
