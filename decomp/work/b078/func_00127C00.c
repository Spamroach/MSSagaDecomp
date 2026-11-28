#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
extern void func_00127560(void);
/* code */
/* Grows a free-able block of list 2 in the gap [prev, next] by merging it with an address neighbour so it holds `size` units. */
FifoBlock *func_00127C00(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *block;
    FifoBlock *nb[2];
    s32 i;

    func_00127560();
    for (block = D_00457208[2][0]; block != NULL; block = block->next) {
        if (func_00126FF8(block, prev, next) != 1 || block->closeCount > 0 || block->lockCount > 0) {
            continue;
        }
        nb[0] = block->unk10;
        nb[1] = block->unk14;
        for (i = 0; i < 2; i++) {
            if (nb[i] != NULL
                && (func_00126FF8(nb[i], prev, next) != 1 || nb[i]->closeCount > 0 || nb[i]->lockCount > 0
                    || nb[i]->size + block->size < size)) {
                nb[i] = NULL;
            }
        }
        if (nb[0] == NULL && nb[1] == NULL) {
            continue;
        }
        if (nb[0] != NULL && nb[1] != NULL) {
            if ((s16)nb[0]->unk1C > (s16)nb[1]->unk1C) {
                nb[1] = NULL;
            } else {
                nb[0] = NULL;
            }
        }
        func_00126C60(block);
        func_00126BD0(block, 1);
        if (nb[0] != NULL) {
            func_00126C60(nb[0]);
            func_00126BD0(nb[0], 0);
            func_00126F18(nb[0], block);
        } else {
            func_00126C60(nb[1]);
            func_00126BD0(nb[1], 0);
            func_00126F18(block, nb[1]);
        }
        return block;
    }
    return NULL;
}
