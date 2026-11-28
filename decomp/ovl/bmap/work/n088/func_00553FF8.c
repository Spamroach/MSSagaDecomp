#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapIdTableEntry { s16 id; u16 unk2; u16 unk4; u16 unk6; } BmapIdTableEntry;
extern BmapIdTableEntry D_00596210[];
/* code */
/* Looks up id in the table D_00596210 (ended by a negative id) and returns its three values; 0 when not found. */
s32 func_00553FF8(s16 id, u16 *out6, u16 *out2, u16 *out4)
{
    s32 i;
    s16 cur;

    if (id == 0x4E8 || id == 0x4EC) {
        return 0;
    }
    for (i = 0; (cur = D_00596210[i].id) >= 0; i++) {
        if (cur == id) {
            *out2 = D_00596210[i].unk2;
            *out4 = D_00596210[i].unk4;
            *out6 = D_00596210[i].unk6;
            return 1;
        }
    }
    return 0;
}
