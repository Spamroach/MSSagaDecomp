#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 func_0010BEB8(void);
/* code */
/* Counts the leading used entries of the read-file table. */
s32 DISC_RegistFileNum(void)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == 0xFFFF) {
            break;
        }
    }
    return i;
}
