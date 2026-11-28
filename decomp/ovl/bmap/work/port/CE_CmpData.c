#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 func_00518098(s32 *def, u8 *data, u8 *bits);
typedef struct CeWork { s32 dataOfs; s32 defIdx; s32 bitPos; } CeWork;
extern CeWork D_005A6200;
/* code */
/* Packs the structure described by def from data into the bit stream; returns the number of bits written. */
s32 CE_CmpData(s32 *def, u8 *data, u8 *bits)
{
    D_005A6200.dataOfs = 0;
    D_005A6200.defIdx = 0;
    D_005A6200.bitPos = 0;
    func_00518098(def, data, bits);
    return D_005A6200.bitPos;
}
