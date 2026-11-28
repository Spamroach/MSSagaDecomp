#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
void func_006A39D0(void)
{
    s32 id;

    for (id = 0x41B; id < 0x441; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}
