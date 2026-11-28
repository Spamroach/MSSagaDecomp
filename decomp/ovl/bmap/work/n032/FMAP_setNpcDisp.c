#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
/* code */
/* Shows (disp != 0) or hides an NPC (flag 0x8000 = hidden); returns whether it was hidden before. */
s32 FMAP_setNpcDisp(FmapNpcEntry *npc, s32 disp)
{
    s32 wasHidden;

    if (npc == NULL) {
        return 0;
    }
    switch (npc->type) {
    case 0:
    case 1:
    case 2:
        if (npc->flags & 0x8000) {
            wasHidden = 1;
        } else {
            wasHidden = 0;
        }
        if (disp) {
            npc->flags &= 0x7FFF;
        } else {
            npc->flags |= 0x8000;
        }
        break;
    case 3:
        break;
    }
    return wasHidden;
}
