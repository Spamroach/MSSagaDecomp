#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvmfNpcInfo { u16 mapId; u16 id; u8 pad4[0x10]; } EvmfNpcInfo;
extern void *EVMF_GetNpcInfo(s32 *count);
/* code */
/* Returns the event NPC entry with this id on the current map, or 0. */
s32 func_00553E98(s16 id)
{
    s32 count;
    EvmfNpcInfo *npc;
    s32 i;

    npc = EVMF_GetNpcInfo(&count);
    for (i = 0; i < count; i++, npc++) {
        if (npc->mapId == GLB_DATA->unk2257A && npc->id == id) {
            return (s32)npc;
        }
    }
    return 0;
}
