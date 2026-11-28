#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
#define GLB_EQUIP ((GlbRecBFA8 *)0x01FE8FA8)
/* code */
/* Returns 1 when the technique's weapon is a shooting weapon, 0 for melee kinds or no technique. */
s32 func_00562130(u16 waza)
{
    u8 kind;

    if (waza == 0x7FFF) {
        return 0;
    }
    waza &= 0x7FFF;
    kind = GLB_EQUIP[GLB_DATA->unk22FC[waza].unk20].unkF;
    if (kind < 5 || kind == 0x1B || kind == 0x1C || kind == 0x23) {
        return 0;
    }
    return 1;
}
