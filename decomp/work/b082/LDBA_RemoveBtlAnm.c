#include "common.h"
#include "game_decls.h"
/* decls */
typedef void (*SysError3Func)(const char *msg, s32 arg0, s32 arg1, s32 arg2, s32 arg3); /* PS2_SysError3 is defined without parameters, but callers pass a message and four zeros */
extern u8 D_00286070;
extern char D_003B8850[];
extern s32 B3D_DelAnimation(s32 id);
/* code */
/* Deletes the battle animations (slots 3..24) loaded by the LDBA loader. */
s32 LDBA_RemoveBtlAnm(void)
{
    s32 id;

    if (D_00286070 != 1) {
        ((SysError3Func)PS2_SysError3)(D_003B8850, 0, 0, 0, 0);
    }
    for (id = 3; id < 25; id++) {
        B3D_DelAnimation(id);
    }
    D_00286070 = 0;
    return 1;
}
