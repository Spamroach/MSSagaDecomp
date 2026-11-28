#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_0059E000[];
extern s32 D_0059E050[];
/* code */
/* Builds the status-display flag word of unit `id` from its MS and pilot status ailments and MS specials. */
s32 func_00564490(u8 id)
{
    s8 msList[16];
    s8 charList[16];
    s32 flags;
    s32 count;
    s32 i;

    flags = 0;
    count = Naibu_GetMsJyotaiIjyo(id, msList);
    for (i = 0; i < count; i++) {
        flags |= D_0059E000[msList[i]];
    }
    if (Naibu_GetMsTokushu(id, 1) == 1) {
        flags |= 0x8;
    }
    if (Naibu_GetMsTokushu(id, 5) == 1) {
        flags |= 0x20;
    }
    if (Naibu_GetMsTokushu(id, 3) == 1) {
        flags |= 0x10;
    }
    count = Naibu_GetCharJyotaiIjyo(id, charList);
    for (i = 0; i < count; i++) {
        flags |= D_0059E050[charList[i]];
    }
    if (Naibu_GetMsTokushu(id, 7) == 1) {
        flags |= 0x20000000;
    }
    if (Naibu_GetMsTokushu(id, 9) == 1) {
        flags |= 0x10000000;
    }
    return flags;
}
