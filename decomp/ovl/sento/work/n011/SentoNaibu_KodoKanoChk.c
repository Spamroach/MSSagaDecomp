#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 0 if the unit can act this turn, -1 if it cannot (reserve member, invalid unit, or blocked by its flags/status). */
s32 SentoNaibu_KodoKanoChk(u8 id)
{
    s32 side;
    s32 flags;
    u16 status;

    side = TekiMikataHantei(id);
    if (side == 1) {
        if (id >= 3 && id < 6) {
            return -1;
        }
        flags = GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk8;
        status = GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk6;
    } else if (side == 2) {
        id -= 6;
        status = GLB_DATA->unk12F60[id].unkA;
        flags = GLB_DATA->unk12F60[id].unkC;
    } else {
        return -1;
    }
    if (flags & 0x10) {
        return -1;
    }
    if (flags & 0x40) {
        return -1;
    }
    if (status & 4) {
        return -1;
    }
    return 0;
}
