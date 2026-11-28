#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvmfItemBoxInfo { s16 id; u8 pad2[0xA]; } EvmfItemBoxInfo;
extern void *EVMF_GetItemBoxInfo(s32 *count);
/* code */
/* Returns the event item box entry with this id, or 0. */
s32 CMMF_DoEvent_CheckItemBox(s16 id)
{
    s32 count;
    EvmfItemBoxInfo *box;
    s32 i;

    box = EVMF_GetItemBoxInfo(&count);
    for (i = 0; i < count; i++, box++) {
        if (box->id == id) {
            return (s32)box;
        }
    }
    return 0;
}
