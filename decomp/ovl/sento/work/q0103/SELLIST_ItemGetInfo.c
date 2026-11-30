#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581938(u8 listNo, s32 *info);
/* code */
/* Copies the current cursor position and selected item of the battle item list (list 1) into info. */
void SELLIST_ItemGetInfo(s32 *info)
{
    func_00581938(1, info);
}
