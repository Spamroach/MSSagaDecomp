#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Evaluates a map condition (flag id in cond[0], bit 15 = negate; cond[1] bit 15 = never): 1 if it holds. */
s32 func_00532248(u16 *cond)
{
    u32 id;
    s32 state;

    if (cond[1] & 0x8000) {
        return 0;
    }
    id = cond[0] & 0x7FFF;
    if (id != 0) {
        if ((u16)(id - 0x514) < 0x2AB) {
            /* event flag bytes */
            id = (u16)(id - 0x514);
            if (!(cond[0] & 0x8000)) {
                if (GLB_DATA->unk22880[id] == 0) {
                    return 0;
                }
            } else {
                if (GLB_DATA->unk22880[id] != 0) {
                    return 0;
                }
            }
            return 1;
        } else if ((u16)(id - 0x7D0) < 0x2B2) {
            /* event arrays 0x60..0x62, 0x100 entries each */
            id = (u16)(id - 0x7D0);
            if (id < 0x100) {
                state = EvtGetHairetsu(0x60, id);
            } else if (id < 0x200) {
                state = EvtGetHairetsu(0x61, id - 0x100);
            } else {
                state = EvtGetHairetsu(0x62, id - 0x200);
            }
            id = state != 3;
            if (!(cond[0] & 0x8000)) {
                return id;
            }
            return id ^ 1;
        } else if (id == 0x30C6) {
            id = EvtGetHensu(0x54) != 0;
            if (!(cond[0] & 0x8000)) {
                return id;
            }
            return id ^ 1;
        } else if (id == 0x30C7) {
            id = EvtGetHensu(0x53) != 0;
            if (!(cond[0] & 0x8000)) {
                return id;
            }
            return id ^ 1;
        } else if ((u16)(id - 0x44C) < 6) {
            /* character slots of the fixed game data, 0xFF = empty */
            if (GLB_DATA->unkB89[id - 0x44C] == 0xFF) {
                return 0;
            }
        } else if ((u16)(id - 0x446) < 6) {
            if (GLB_DATA->unkB89[id - 0x446] == 0xFF) {
                return 0;
            }
        }
    }
    return 1;
}
