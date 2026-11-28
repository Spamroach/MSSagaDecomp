#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern void func_005308A8(void);
/* code */
/* Removes the fade task and its resources. */
void FMAP_PreloadObjCancelAll(void)
{
    func_005308A8();
}
