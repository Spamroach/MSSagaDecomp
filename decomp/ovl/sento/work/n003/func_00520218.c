#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005DD808[11][2];
/* code */
/* Sets a per-unit flag byte (kind 2 -> byte 0, kind 4 -> byte 1) to 3 for a party member or enemy; hangs on an invalid unit number. */
void func_00520218(u8 id, s8 kind)
{
    s32 side;
    u8 slot;

    if (id >= 11) {
        for (;;) {
        }
    }
    side = TekiMikataHantei(id);
    if (side == 1) {
        slot = NAIBU_DATA->mikata[id];
    } else if (side == 2) {
        slot = id;
    }
    switch (kind) {
    case 2:
        D_005DD808[slot][0] = 3;
        break;
    case 4:
        D_005DD808[slot][1] = 3;
        break;
    }
}
