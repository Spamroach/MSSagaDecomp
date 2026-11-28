#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_0058DBA0[];
/* code */
/* Maps a terrain attribute to its terrain kind (table for the first 12, attribute - 4 otherwise). */
u16 func_00523580(u8 zokusei)
{
    if (zokusei >= 12) {
        return zokusei - 4;
    }
    return D_0058DBA0[zokusei];
}
