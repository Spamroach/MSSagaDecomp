#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_0052F7D8(s16 no, s32 fileNo, s16 msNo, s16 arg3);
/* code */
/* Sets split-load slot `no` to file `fileNo` (no MS model). */
void func_0052F750(s16 no, s32 fileNo, s16 arg2)
{
    func_0052F7D8(no, fileNo, -1, arg2);
}
