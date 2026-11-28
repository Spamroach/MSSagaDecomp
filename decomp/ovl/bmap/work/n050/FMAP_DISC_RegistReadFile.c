#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 D_00626BB0[8];
extern s16 D_00626BC0[8];
extern s16 D_00626BD0[8];
/* code */
/* Starts reading file `fileId` unless a read or cancel of the same file is still pending (then returns -1). */
s8 FMAP_DISC_RegistReadFile(u16 fileId, u8 type, u32 arg2)
{
    s16 i;

    for (i = 0; i < 8; i++) {
        if ((D_00626BB0[i] != -1 || D_00626BC0[i] != -1) && fileId == D_00626BD0[i]) {
            return -1;
        }
    }
    return _DISC_RegistReadFile(fileId, type, arg2);
}
