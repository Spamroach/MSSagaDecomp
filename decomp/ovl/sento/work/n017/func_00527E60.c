#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00526FB8(s32 partNo, s32 *effectKind, s32 *flag);
/* code */
/* Classifies a part by its use category: 0 for categories below 5, 1 for 5..7, 2 otherwise. */
s32 func_00527E60(s32 partNo)
{
    s32 effectKind;
    s32 flag;
    u32 kind;

    kind = func_00526FB8(partNo, &effectKind, &flag);
    if (kind < 5) {
        return 0;
    }
    if (kind - 5 < 3) {
        return 1;
    }
    return 2;
}
