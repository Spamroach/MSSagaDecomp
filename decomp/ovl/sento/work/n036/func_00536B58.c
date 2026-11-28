#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void *D_005DE788[20];
/* code */
/* Calls every registered funnel callback with `arg` and the callback's index. */
void func_00536B58(s32 arg)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (D_005DE788[i] != NULL) {
            ((void (*)(s32, u8))D_005DE788[i])(arg, i);
        }
    }
}
