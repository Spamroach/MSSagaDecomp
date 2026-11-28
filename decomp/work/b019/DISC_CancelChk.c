#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns the cancel state of a read request: 0 cancelling, 1 done/cancelled, -1 still idle. */
s32 DISC_CancelChk(s8 readId)
{
    s32 i;

    if ((u8)readId > 10) {
        for (;;) {
        }
    }
    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == 0xFFFF) {
            continue;
        }
        if (D_003CABB0[i].handle != readId) {
            continue;
        }
        switch (D_003CABB0[i].unk7) {
        case 2:
        case 3:
            return 0;
        case 0:
            return -1;
        case 1:
        case 4:
            return 1;
        }
    }
    return 1;
}
