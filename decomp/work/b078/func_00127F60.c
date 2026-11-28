#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FifoBlock { s16 handle; s16 state; s32 id; struct FifoBlock *prev; struct FifoBlock *next; struct FifoBlock *unk10; struct FifoBlock *unk14; u16 block; u16 size; u16 unk1C; s8 closeCount; s8 lockCount; } FifoBlock;
extern FifoBlock *func_00127148(FifoBlock *from, FifoBlock *to);
extern FifoBlock *func_001276D8(s32 size, FifoBlock *prev, FifoBlock *next);
/* code */
/* Compacts gaps between locked blocks in [prev, next] by moving their used blocks around until a best-fit allocation of `size` succeeds. */
FifoBlock *func_00127F60(s32 size, FifoBlock *prev, FifoBlock *next)
{
    FifoBlock *gap[2];
    FifoBlock *src;
    FifoBlock *dst;
    FifoBlock *result;

    if (prev == NULL) {
        gap[1] = func_00126D18(0);
    } else {
        gap[1] = prev->unk14;
    }
    if (gap[1] == NULL) {
        return NULL;
    }
    gap[0] = prev;
    do {
        while (gap[1] != next && func_00126FF8(gap[1], prev, next) == 1
               && !(gap[1]->state == 2 && gap[1]->lockCount > 0)) {
            gap[1] = gap[1]->unk14;
        }
        if (func_00127118(gap[0], gap[1]) >= size) {
            while ((src = func_00127148(gap[0], gap[1])) != NULL) {
                dst = func_00127598(src->size, (s32)gap[0], (s32)gap[1]);
                if (dst != NULL) {
                    if (dst->state != 1) {
                        func_00126C60(dst);
                        func_00126BD0(dst, 1);
                    }
                    func_001271E0(dst, src->size);
                    func_001272A8(dst, src);
                    func_00127398(gap[0], gap[1]);
                    result = func_001276D8(size, gap[0], gap[1]);
                    if (result != NULL) {
                        return result;
                    }
                } else {
                    break;
                }
            }
            func_00127398(gap[0], gap[1]);
            result = func_001276D8(size, gap[0], gap[1]);
            if (result != NULL) {
                return result;
            }
        }
        gap[0] = gap[1];
        if (gap[1] == next) {
            return NULL;
        }
        if (gap[1]->unk14 == next) {
            return NULL;
        }
        gap[1] = gap[1]->unk14;
    } while (gap[1] != next);
    return NULL;
}
