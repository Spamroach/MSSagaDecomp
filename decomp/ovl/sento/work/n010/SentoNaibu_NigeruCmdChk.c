#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 0 if escaping from this battle is allowed (flag byte unk12F5E != 1), else -1. */
s32 SentoNaibu_NigeruCmdChk(void)
{
    if (GLB_DATA->unk12F5E != 1) {
        return 0;
    }
    return -1;
}
