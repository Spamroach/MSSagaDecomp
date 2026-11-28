#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_00121FE8(const char *fmt, ...);
extern B3d2DDrawPrim *D_004430E0;
extern s32 D_00443110;
/* code */
/* Returns the 2D draw primitive for an id, or NULL (with a log message) if the id is out of range. */
B3d2DDrawPrim *B3D_Get2DDrawPrim(s32 id)
{
    if (id >= D_00443110 || id < 0) {
        func_00121FE8("B3D_Get2DDrawPrim::drawID error... \n", id);
        return NULL;
    }
    return &D_004430E0[id];
}
