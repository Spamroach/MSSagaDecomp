#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EvtHaichiEntry { u16 flags; u8 index[4]; } EvtHaichiEntry;
extern EvtHaichiEntry *D_003CAB88;
/* code */
/* Returns the data type of an event variable id (2 for ids above 0xBFFF, else the top bit of its layout entry). */
s32 GetDataType(u32 id)
{
    EvtHaichiEntry *entry;

    if (id < 0xC000) {
        entry = &D_003CAB88[id];
        return entry->flags >> 15;
    }
    return 2;
}
