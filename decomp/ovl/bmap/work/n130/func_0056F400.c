#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_6988C0(s16 no, s8 flag1, s8 flag2, s8 flag4);
/* code */
/* Removes guest `no` from the party. */
void func_0056F400(s16 no)
{
    func_6988C0(no, 1, 0, 0);
}
