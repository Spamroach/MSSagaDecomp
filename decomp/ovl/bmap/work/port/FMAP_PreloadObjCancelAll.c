#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_00534BE0(void);
/* code */
/* Removes the fade task and its resources. */
void FMAP_PreloadObjCancelAll(void)
{
    func_00534BE0();
}
