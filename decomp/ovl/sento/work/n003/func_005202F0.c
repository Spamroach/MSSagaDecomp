#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005DD820[11][4];
/* code */
/* Sets a per-unit flag byte (kind 0 -> byte 0 = 5, kind 1 -> byte 1 = 3, kind 2 -> byte 2 = 1) for a party member or enemy; hangs on an invalid unit number. */
void func_005202F0(u8 id, s8 kind)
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
    case 0:
        D_005DD820[slot][0] = 5;
        break;
    case 1:
        D_005DD820[slot][1] = 3;
        break;
    case 2:
        D_005DD820[slot][2] = 1;
        break;
    }
}
