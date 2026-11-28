#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscPtTable { u16 count; u8 id; u8 pad3[0xCC3D]; } DiscPtTable;
extern DiscPtTable D_003CAC78[1];
/* code */
/* Finds the table that holds entry *index, stores its id and makes *index relative to it; -1 if none. */
s32 DISC_GetPtId(u16 *index, u8 *id)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_003CAC78[i].count >= *index) {
            *id = D_003CAC78[i].id;
            if (i > 0) {
                *index -= D_003CAC78[i - 1].count;
            }
            return 0;
        }
    }
    return -1;
}
