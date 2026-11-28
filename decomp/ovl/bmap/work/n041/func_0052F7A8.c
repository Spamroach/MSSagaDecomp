#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_0052F7D8(s16 no, s32 fileNo, s16 msNo, s16 arg3);
/* code */
/* Sets split-load slot `no` to MS model `msNo` (no file). */
void func_0052F7A8(s16 no, s16 msNo)
{
    func_0052F7D8(no, -1, msNo, -1);
}
