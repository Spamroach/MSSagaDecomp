#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 func_0056F030(s32 unitNo, s32 type);
extern s32 func_0056F0D0(s32 unitNo, s32 side);
/* code */
/* Sets the per-slot flag of a unit (no >= 0) or MS (no < 0) for one slot, or for all slots when slot is 11. */
void func_0056ED10(s32 no, s32 slot, s32 value)
{
    GlbRecBD8 *ms;
    GlbRec1DA8 *unit;
    s32 idx;
    s32 count;

    idx = no;
    if (idx < 0) {
        idx = -idx - 1;
    }
    count = 1;
    if (slot == 11) {
        count = 11;
        slot = 0;
    }
    for (; count > 0; count--, slot++) {
        if (no < 0) {
            ms = &GLB_DATA->unkBD8[idx];
            if (slot == 0) {
                if (ms->unk20[0] != 0xFFFF) {
                    ms->unk34[0] = value;
                }
            } else if (slot == 1) {
                if (ms->unk20[1] != 0xFFFF) {
                    ms->unk34[1] = value;
                }
            } else if (slot == 2) {
                if (ms->unk20[2] != 0xFFFF) {
                    ms->unk34[2] = value;
                }
            } else if (slot == 3) {
                if (ms->unk20[3] != 0xFFFF) {
                    ms->unk34[3] = value;
                }
            } else if (slot == 4) {
                if (ms->unk20[4] != 0xFFFF) {
                    ms->unk34[4] = value;
                }
            } else if (slot == 5) {
                if (ms->unk20[5] != 0xFFFF) {
                    ms->unk34[5] = value;
                }
            } else if (slot == 6) {
                if (func_0056F0D0(no, 0)) {
                    ms->unk34[6] = value;
                }
            } else if (slot == 7) {
                if (func_0056F0D0(no, 1)) {
                    ms->unk34[7] = value;
                }
            }
        } else {
            unit = &GLB_DATA->unk1DA8[idx];
            if (slot == 0) {
                if (unit->unk52[0] != 0xFFFF) {
                    unit->unk66[0] = value;
                }
            } else if (slot == 1) {
                if (unit->unk52[1] != 0xFFFF) {
                    unit->unk66[1] = value;
                }
            } else if (slot == 2) {
                if (unit->unk52[2] != 0xFFFF) {
                    unit->unk66[2] = value;
                }
            } else if (slot == 3) {
                if (unit->unk52[3] != 0xFFFF) {
                    unit->unk66[3] = value;
                }
            } else if (slot == 4) {
                if (unit->unk52[4] != 0xFFFF) {
                    unit->unk66[4] = value;
                }
            } else if (slot == 5) {
                if (unit->unk52[5] != 0xFFFF) {
                    unit->unk66[5] = value;
                }
            } else if (slot == 6) {
                if (func_0056F0D0(no, 0)) {
                    unit->unk66[6] = value;
                }
            } else if (slot == 7) {
                if (func_0056F0D0(no, 1)) {
                    unit->unk66[7] = value;
                }
            } else if (slot == 8) {
                if (func_0056F030(idx, 2)) {
                    unit->unk66[8] = value;
                }
            } else if (slot == 9) {
                if (func_0056F030(idx, 3)) {
                    unit->unk66[9] = value;
                }
            } else if (slot == 10) {
                if (func_0056F030(idx, 4)) {
                    unit->unk66[10] = value;
                }
            }
        }
    }
}
