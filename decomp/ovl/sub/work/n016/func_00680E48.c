#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SbmMapItemEntry { u16 unk0; u16 unk2; u16 unk4; } SbmMapItemEntry;
extern SbmMapItemEntry D_006A6628[3];
/* code */
/* Looks an item up in the 3-entry map-item table: stores the request kind in *kind and the message number in *msgNo, returns the target mode (0 = not a map item). */
s32 func_00680E48(s32 itemNo, s32 *kind, s32 *msgNo)
{
    SbmMapItemEntry *entry;
    u32 i;

    *msgNo = -1;
    entry = D_006A6628;
    for (i = 0; i < 3; i++, entry++) {
        if (entry->unk2 == itemNo) {
            break;
        }
    }
    if (i != 3 && (s16)entry->unk0 == 6) {
        if (entry->unk4 == 1) {
            *kind = 2;
            *msgNo = 0xED;
            return 2;
        } else if (entry->unk4 == 2) {
            *kind = 1;
            *msgNo = 0xED;
            return 1;
        } else if (entry->unk4 == 3) {
            *kind = 3;
            *msgNo = 0xEE;
            return 2;
        } else if (entry->unk4 == 4) {
            *kind = 4;
            *msgNo = 0xEF;
            return 2;
        } else if (entry->unk4 == 5) {
            *kind = 5;
            return 2;
        }
    }
    *kind = 0;
    return 0;
}
