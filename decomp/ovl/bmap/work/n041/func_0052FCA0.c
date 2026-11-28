#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_0052F780(s16 objNo, s32 arg1);
/* code */
/* Releases split-load slots 63 down to 0 (mode 0) or down to 1 (mode 1). */
void func_0052FCA0(u8 mode)
{
    s32 i;
    s32 last;

    switch (mode) {
    case 0:
        last = 0;
        break;
    case 1:
        last = 1;
        break;
    }
    for (i = 63; i >= last; i--) {
        func_0052F780(i, -1);
    }
}
