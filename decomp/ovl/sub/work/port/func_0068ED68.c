#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
/* Unlinks the 2D draw primitives 0x53A-0x53F. */
void func_0068ED68(void)
{
    s32 id;

    for (id = 0x53A; id < 0x540; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}
