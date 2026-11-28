#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059891C;
/* code */
/* Closes the menu windows and deletes the menu task. */
s32 func_0056F5E0(void)
{
    func_6AA008();
    SYS_DelTask(D_0059891C);
    D_0059891C = NULL;
    return 1;
}
