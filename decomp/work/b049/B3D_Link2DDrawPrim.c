#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_00121FE8(const char *fmt, ...);
extern s32 D_00443110;
extern B3d2DDrawPrim *D_00285E80;
/* code */
/* Inserts a 2D draw primitive into the active draw list after the nearest lower-id active one. */
s32 B3D_Link2DDrawPrim(s32 id)
{
    B3d2DDrawPrim *prim;
    B3d2DDrawPrim *prev;
    s32 i;

    prim = B3D_Get2DDrawPrim(id);
    if (id < 0 || id >= D_00443110) {
        func_00121FE8("B3D_Link2DDrawPrim::hanlde invalid %d\n", id);
        return -1;
    }
    if (prim->unk14 & 1) {
        func_00121FE8("B3D_Link2DDrawPrim::drawID:%d used... \n", id);
        return -1;
    }
    if (id != 0) {
        for (i = id - 1; ; i--) {
            if (i < 0) {
                goto first;
            }
            prev = B3D_Get2DDrawPrim(i);
            if (prev->unk14 & 1) {
                break;
            }
        }
        prim->next = prev->next;
        prev->next = prim;
        goto linked;
    }
first:
    prim->next = D_00285E80;
    D_00285E80 = prim;
linked:
    prim->unk14 = 1;
    return 1;
}
