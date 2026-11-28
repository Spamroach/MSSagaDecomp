#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_00626BB0[8];
extern s16 D_00626BC0[8];
extern s16 D_00626BD0[8];
/* code */
/* Cancels a disc read; if the cancel is deferred, remembers the read id and file in a free slot. */
void FMAP_DISC_ReadCancel(s16 readId, s16 fileNo)
{
    s16 i;

    switch (DISC_ReadCancel(readId)) {
    case -1:
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            if (D_00626BB0[i] == -1 && D_00626BC0[i] == -1) {
                D_00626BC0[i] = readId;
                D_00626BD0[i] = fileNo;
                return;
            }
        }
        break;
    case -2:
        for (i = 0; i < 8; i++) {
            if (D_00626BB0[i] == -1 && D_00626BC0[i] == -1) {
                D_00626BB0[i] = readId;
                D_00626BD0[i] = fileNo;
                return;
            }
        }
        break;
    }
}
