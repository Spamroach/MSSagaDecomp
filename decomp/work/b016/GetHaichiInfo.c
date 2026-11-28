#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct HaichiInfo { s32 index; u8 bits; u8 shift; u8 type; } HaichiInfo;
typedef struct HaichiEntry { u16 flags; u8 index[4]; } HaichiEntry;
extern HaichiEntry *D_003CAB88;
/* code */
/* Decodes entry `id` of the event variable layout table into word index, bit width, bit shift and type. */
void GetHaichiInfo(HaichiInfo *info, u16 id)
{
    HaichiEntry *entry = &D_003CAB88[id];
    s32 i;

    info->index = 0;
    for (i = 3; i >= 0; i--) {
        info->index <<= 8;
        info->index += entry->index[i];
    }
    if (!(entry->flags & 0x8000)) {
        info->shift = (entry->flags & 0x1F00) >> 8;
    } else {
        info->shift = ((entry->flags & 0x1FE0) >> 5) + 1;
    }
    info->bits = (entry->flags & 0x1F) + 1;
    info->type = (entry->flags & 0x6000) >> 13;
}
